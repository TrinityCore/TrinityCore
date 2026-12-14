ALTER TABLE `character_transmog_outfits` ADD `rangedEnchant` int NOT NULL DEFAULT '0' AFTER `offHandEnchant`;

UPDATE `character_inventory` SET `slot`=`slot`+3 WHERE `bag`=0 AND `slot`>=69;

UPDATE `item_instance` SET `enchantments`=INSERT(`enchantments`, CHAR_LENGTH(SUBSTRING_INDEX(`enchantments`, ' ', 24)) + 2, 0, '0 0 0 ');
