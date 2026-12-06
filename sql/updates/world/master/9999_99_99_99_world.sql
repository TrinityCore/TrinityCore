DELETE FROM `command` WHERE `name`='bnetaccount set 2fa';
INSERT INTO `command` (`name`,`help`) VALUES
('bnetaccount set 2fa','Syntax: .bnetaccount set 2fa $account $secret\nEnable two-factor authentication for battle.net account with base32 encoded $secret. Use \'off\' as $secret to disable it.');
