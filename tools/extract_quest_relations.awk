#!/usr/bin/awk -f
# Extract quest-giver relations from a WowPacketParser text parse.
# Emits: <S|E>\t<creatureEntry>\t<questId>
#   S = creature_queststarter (SMSG_QUEST_GIVER_QUEST_DETAILS)
#   E = creature_questender   (SMSG_QUEST_GIVER_OFFER_REWARD_MESSAGE)
/^ServerToClient:|^ClientToServer:/ {
    # new packet: flush nothing (already emitted inline), reset state
    mode = ""; entry = ""; quest = ""
    if ($0 ~ /SMSG_QUEST_GIVER_QUEST_DETAILS/)          mode = "S"
    else if ($0 ~ /SMSG_QUEST_GIVER_OFFER_REWARD_MESSAGE/) mode = "E"
    next
}
mode == "S" {
    if (entry == "" && $0 ~ /QuestGiverGUID:.*Creature.*Entry: [0-9]+/) {
        match($0, /Entry: ([0-9]+)/, a); entry = a[1]
    }
    if (quest == "" && $0 ~ /^QuestID: [0-9]+/) {
        match($0, /QuestID: ([0-9]+)/, b); quest = b[1]
    }
    if (entry != "" && quest != "") { print "S\t" entry "\t" quest; mode = "" }
    next
}
mode == "E" {
    if (entry == "" && $0 ~ /QuestGiverOfferRewardData\) QuestGiverGUID:.*Entry: [0-9]+/) {
        match($0, /Entry: ([0-9]+)/, a); entry = a[1]
    }
    if (quest == "" && $0 ~ /QuestGiverOfferRewardData\) QuestID: [0-9]+/) {
        match($0, /QuestID: ([0-9]+)/, b); quest = b[1]
    }
    if (entry != "" && quest != "") { print "E\t" entry "\t" quest; mode = "" }
    next
}
