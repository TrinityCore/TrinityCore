ALTER TABLE `battlenet_accounts` ADD COLUMN `totp_secret` varbinary(128) DEFAULT NULL AFTER `verifier`;

UPDATE `battlenet_accounts` ba JOIN `account` a ON a.`battlenet_account` = ba.`id` SET ba.`totp_secret` = a.`totp_secret` WHERE a.`totp_secret` IS NOT NULL;

ALTER TABLE `account` DROP COLUMN `totp_secret`;
