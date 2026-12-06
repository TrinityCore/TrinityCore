ALTER TABLE `battlenet_accounts` ADD COLUMN `totp_secret` varbinary(128) DEFAULT NULL AFTER `verifier`;
