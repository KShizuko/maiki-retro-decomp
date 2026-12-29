/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES latin1 */;
/*!40103 SET @OLD_TIME_ZONE=@@TIME_ZONE */;
/*!40103 SET TIME_ZONE='+00:00' */;
/*!40014 SET @OLD_UNIQUE_CHECKS=@@UNIQUE_CHECKS, UNIQUE_CHECKS=0 */;
/*!40014 SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0 */;
/*!40101 SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='NO_AUTO_VALUE_ON_ZERO' */;
/*!40111 SET @OLD_SQL_NOTES=@@SQL_NOTES, SQL_NOTES=0 */;
DROP TABLE IF EXISTS `account`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `account` (
  `id` int(4) unsigned zerofill NOT NULL AUTO_INCREMENT,
  `name` char(32) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL,
  `sex` int(4) unsigned zerofill NOT NULL,
  `age` int(4) unsigned zerofill NOT NULL,
  `phone` char(16) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL,
  `email` char(128) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL,
  `address` char(128) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL,
  `idnumber` char(32) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL,
  `password` char(16) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL,
  PRIMARY KEY (`id`),
  KEY `ix_name` (`name`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1 COLLATE=latin1_swedish_ci;
/*!40101 SET character_set_client = @saved_cs_client */;
LOCK TABLES `account` WRITE;
/*!40000 ALTER TABLE `account` DISABLE KEYS */;
/*!40000 ALTER TABLE `account` ENABLE KEYS */;
UNLOCK TABLES;
DROP TABLE IF EXISTS `del_user`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `del_user` (
  `name` varchar(15) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL,
  `mate` varchar(15) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL,
  `lookface` int(4) unsigned NOT NULL,
  `hair` smallint(2) unsigned NOT NULL,
  `money` int(4) unsigned NOT NULL,
  `money_saved` int(4) unsigned NOT NULL,
  `task_data` int(4) unsigned NOT NULL,
  `level` tinyint(1) unsigned NOT NULL,
  `exp` int(4) NOT NULL,
  `force` smallint(2) unsigned NOT NULL,
  `physique` smallint(2) unsigned NOT NULL,
  `Speed` smallint(2) unsigned NOT NULL,
  `health` smallint(2) unsigned NOT NULL,
  `soul` smallint(2) unsigned NOT NULL,
  `additional_point` smallint(2) unsigned NOT NULL,
  `auto_allot` tinyint(1) unsigned NOT NULL,
  `life` smallint(2) unsigned NOT NULL,
  `mana` smallint(2) unsigned NOT NULL,
  `profession` tinyint(2) unsigned NOT NULL,
  `deed` int(4) NOT NULL,
  `pk` smallint(2) NOT NULL,
  `nobility` tinyint(1) unsigned NOT NULL,
  `medal` varchar(64) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL,
  `medal_select` tinyint(4) unsigned NOT NULL,
  `metempsychosis` tinyint(1) unsigned NOT NULL,
  `syndicate_id` int(4) unsigned NOT NULL,
  `recordmap_id` int(4) unsigned NOT NULL,
  `recordx` smallint(2) unsigned NOT NULL,
  `recordy` smallint(2) unsigned NOT NULL,
  `account_id` int(4) unsigned NOT NULL,
  `id` int(4) unsigned NOT NULL AUTO_INCREMENT,
  `last_login` int(8) unsigned NOT NULL,
  `task_mask` int(4) unsigned NOT NULL,
  `time_of_life` int(4) unsigned NOT NULL,
  `virtue` int(4) unsigned NOT NULL,
  `home_id` int(4) unsigned NOT NULL,
  `title` varchar(64) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL,
  `title_select` tinyint(4) unsigned NOT NULL,
  `lock_key` int(4) unsigned NOT NULL,
  PRIMARY KEY (`id`),
  KEY `index_account_id` (`account_id`),
  KEY `index_name` (`name`),
  KEY `index_level` (`level`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1 COLLATE=latin1_swedish_ci;
/*!40101 SET character_set_client = @saved_cs_client */;
LOCK TABLES `del_user` WRITE;
/*!40000 ALTER TABLE `del_user` DISABLE KEYS */;
/*!40000 ALTER TABLE `del_user` ENABLE KEYS */;
UNLOCK TABLES;
DROP TABLE IF EXISTS `fee`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `fee` (
  `time_stamp` char(14) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL DEFAULT '',
  `server_name` char(15) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL DEFAULT '',
  `user_name` char(15) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL DEFAULT '',
  `user_id` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `start_time` char(19) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL DEFAULT '',
  `last_point` char(19) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL DEFAULT '',
  `end_time` char(19) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL DEFAULT '',
  `fee_name` char(15) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL DEFAULT '',
  `fee_id` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `fee_type` char(15) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL DEFAULT '',
  `point` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `end_type` char(15) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL DEFAULT '',
  `ip_addr` char(15) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL DEFAULT ''
) ENGINE=MyISAM DEFAULT CHARSET=latin1 COLLATE=latin1_swedish_ci;
/*!40101 SET character_set_client = @saved_cs_client */;
LOCK TABLES `fee` WRITE;
/*!40000 ALTER TABLE `fee` DISABLE KEYS */;
/*!40000 ALTER TABLE `fee` ENABLE KEYS */;
UNLOCK TABLES;
DROP TABLE IF EXISTS `logon`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `logon` (
  `time_stamp` char(14) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL DEFAULT '',
  `account` char(15) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL DEFAULT '',
  `account_id` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `fee_type` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `server` char(15) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL DEFAULT '',
  `authen` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `client_ip` char(15) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL DEFAULT '',
  `fee_account` char(15) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL DEFAULT '',
  `notify` char(15) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL DEFAULT '',
  `rejoin` tinyint(1) unsigned zerofill NOT NULL DEFAULT 0
) ENGINE=MyISAM DEFAULT CHARSET=latin1 COLLATE=latin1_swedish_ci;
/*!40101 SET character_set_client = @saved_cs_client */;
LOCK TABLES `logon` WRITE;
/*!40000 ALTER TABLE `logon` DISABLE KEYS */;
/*!40000 ALTER TABLE `logon` ENABLE KEYS */;
UNLOCK TABLES;
DROP TABLE IF EXISTS `point001`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `point001` (
  `account_id` int(4) unsigned zerofill NOT NULL,
  `type` int(4) unsigned zerofill NOT NULL,
  `point` int(4) unsigned zerofill NOT NULL,
  `pointtime` int(4) unsigned zerofill NOT NULL,
  `online` int(4) unsigned zerofill NOT NULL,
  `licence` int(4) unsigned NOT NULL,
  `netbar_ip` char(15) DEFAULT NULL,
  `ip_mask` char(15) DEFAULT NULL,
  PRIMARY KEY (`account_id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1 COLLATE=latin1_swedish_ci;
/*!40101 SET character_set_client = @saved_cs_client */;
LOCK TABLES `point001` WRITE;
/*!40000 ALTER TABLE `point001` DISABLE KEYS */;
/*!40000 ALTER TABLE `point001` ENABLE KEYS */;
UNLOCK TABLES;
DROP TABLE IF EXISTS `serial`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `serial` (
  `time_stamp` char(14) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL DEFAULT '',
  `account_id` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `serial` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `serial_str` varchar(15) CHARACTER SET latin1 COLLATE latin1_bin NOT NULL DEFAULT ''
) ENGINE=MyISAM DEFAULT CHARSET=latin1 COLLATE=latin1_swedish_ci;
/*!40101 SET character_set_client = @saved_cs_client */;
LOCK TABLES `serial` WRITE;
/*!40000 ALTER TABLE `serial` DISABLE KEYS */;
/*!40000 ALTER TABLE `serial` ENABLE KEYS */;
UNLOCK TABLES;
INSERT INTO account SET id=1, name='izanami', password='izanami', sex=0, age=0, phone='', email='', address='', idnumber='';
INSERT INTO point001 SET account_id=1, type=1, point=1000, pointtime=0, online=0, licence=0, netbar_ip='', ip_mask='';
INSERT INTO account SET id=2, name='izanagi', password='izanagi', sex=0, age=0, phone='', email='', address='', idnumber='';
INSERT INTO point001 SET account_id=2, type=1, point=1000, pointtime=0, online=0, licence=0, netbar_ip='', ip_mask='';
/*!40103 SET TIME_ZONE=@OLD_TIME_ZONE */;
/*!40101 SET SQL_MODE=@OLD_SQL_MODE */;
/*!40014 SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS */;
/*!40014 SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS */;
/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
/*!40111 SET SQL_NOTES=@OLD_SQL_NOTES */;
