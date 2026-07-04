-- TC Dot Chat: press "." to open the chat edit box with a leading dot already
-- typed, exactly like "/" does -- handy for the server's ".commands" (.bot add,
-- .additem, ...). Pure client UI; no server changes involved.

-- Labels shown in Options -> Key Bindings -> "TC Dot Chat".
BINDING_HEADER_TCDOTCHAT = "TC Dot Chat"
BINDING_NAME_TCDOTCHAT_OPEN = "Open chat with a leading dot (.)"

-- Open the default chat edit box and pre-fill a single dot, cursor after it.
function TCDotChat_Open()
    local box = (ChatEdit_ChooseBoxForSend and ChatEdit_ChooseBoxForSend())
             or (DEFAULT_CHAT_FRAME and DEFAULT_CHAT_FRAME.editBox)
    if not box then return end
    ChatEdit_ActivateChat(box)
    box:SetText(".")
    box:SetCursorPosition(box:GetNumLetters())
    box:HighlightText(0, 0)
end

local f = CreateFrame("Frame")
f:RegisterEvent("PLAYER_LOGIN")
f:SetScript("OnEvent", function()
    TCDotChatDB = TCDotChatDB or {}
    -- First run only: auto-bind "." so it "just works" like "/". We do this once
    -- (tracked in the SavedVariable) so we never fight a rebind you make later.
    -- If "." is already claimed by something else, we leave it -- bind "Open chat
    -- with a leading dot" to any key under Key Bindings instead.
    if not TCDotChatDB.autobound then
        TCDotChatDB.autobound = true
        local current = GetBindingAction(".")
        if current == nil or current == "" or current == "TCDOTCHAT_OPEN" then
            SetBinding(".", "TCDOTCHAT_OPEN")
            SaveBindings(GetCurrentBindingSet())
        end
    end
end)
