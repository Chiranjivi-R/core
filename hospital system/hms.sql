-- phpMyAdmin SQL Dump
-- version 5.0.2
-- https://www.phpmyadmin.net/
--
-- Host: 127.0.0.1
-- Generation Time: May 16, 2025 at 01:08 PM
-- Server version: 10.4.11-MariaDB
-- PHP Version: 7.2.29

SET SQL_MODE = "NO_AUTO_VALUE_ON_ZERO";
START TRANSACTION;
SET time_zone = "+00:00";

/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;

--
-- Database: `hms`
--

-- --------------------------------------------------------

--
-- Table structure for table `doctors`
--

CREATE TABLE `doctors` (
  `did` int(11) NOT NULL,
  `email` varchar(50) NOT NULL,
  `doctorname` varchar(50) NOT NULL,
  `dept` varchar(100) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

--
-- Dumping data for table `doctors`
--

INSERT INTO `doctors` (`did`, `email`, `doctorname`, `dept`) VALUES
(1, 'chandan@gmail.com', 'Chandan', 'Cardiologists'),
(2, 'srivatsa@gmail.com', 'Srivatsa', 'Dermatologists'),
(3, 'gokul@gmail.com', 'Gokul', 'Anesthesiologists'),
(4, 'chandann@gmail', 'Chandan', 'Endocrinologists'),
(5, 'bharath@gmail.com', 'Bharath', 'corona');

-- --------------------------------------------------------

--
-- Table structure for table `patients`
--

CREATE TABLE `patients` (
  `pid` int(11) NOT NULL,
  `email` varchar(50) NOT NULL,
  `name` varchar(50) NOT NULL,
  `gender` varchar(50) NOT NULL,
  `slot` varchar(50) NOT NULL,
  `disease` varchar(50) NOT NULL,
  `time` time NOT NULL,
  `date` date NOT NULL,
  `dept` varchar(50) NOT NULL,
  `number` varchar(12) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

--
-- Dumping data for table `patients`
--

INSERT INTO `patients` (`pid`, `email`, `name`, `gender`, `slot`, `disease`, `time`, `date`, `dept`, `number`) VALUES
(2, 'chandan1@gmail.com', 'Chandan Kumar', 'Male', 'evening', 'cold', '21:20:00', '2025-02-02', 'ortho11predict', '9874561110'),
(5, 'patient@gmail.com', 'Gokul', 'Male', 'morning', 'fever', '18:06:00', '2025-11-18', 'Cardiologists', '9874563210'),
(7, 'patient@gmail.com', 'Chandan', 'Male', 'evening', 'cold', '22:18:00', '2025-11-05', 'Dermatologists', '9874563210'),
(8, 'patient@gmail.com', 'Chandan', 'Male', 'evening', 'cold', '22:18:00', '2025-11-05', 'Dermatologists', '9874563210'),
(9, 'chandan@example.com', 'Chandan', 'Male', 'morning', 'cold', '17:27:00', '2025-11-26', 'Anesthesiologists', '9874563210'),
(10, 'chandan@gmail.com', 'Chandan', 'Male', 'evening', 'fever', '16:25:00', '2025-12-09', 'Cardiologists', '9874589654'),
(15, 'akash@gmail.com', 'Akash', 'Male', 'morning', 'corona', '20:42:00', '2025-01-23', 'Anesthesiologists', '9874563210'),
(16, 'akash@gmail.com', 'Akash', 'Male', 'evening', 'fever', '15:46:00', '2025-01-31', 'Endocrinologists', '9874587496'),
(17, 'bharath@gmail.com', 'Bharath', 'Male', 'evening', 'fever', '15:48:00', '2025-01-23', 'Endocrinologists', '9874563210');

--
-- Triggers `patients`
--
DELIMITER $$
CREATE TRIGGER `PatientDelete` BEFORE DELETE ON `patients` FOR EACH ROW INSERT INTO trigr VALUES(null,OLD.pid,OLD.email,OLD.name,'PATIENT DELETED',NOW())
$$
CREATE TRIGGER `PatientUpdate` AFTER UPDATE ON `patients` FOR EACH ROW INSERT INTO trigr VALUES(null,NEW.pid,NEW.email,NEW.name,'PATIENT UPDATED',NOW())
$$
CREATE TRIGGER `patientinsertion` AFTER INSERT ON `patients` FOR EACH ROW INSERT INTO trigr VALUES(null,NEW.pid,NEW.email,NEW.name,'PATIENT INSERTED',NOW())
$$
DELIMITER ;

-- --------------------------------------------------------

--
-- Table structure for table `test`
--

CREATE TABLE `test` (
  `id` int(11) NOT NULL,
  `name` varchar(20) NOT NULL,
  `email` varchar(20) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

--
-- Dumping data for table `test`
--

INSERT INTO `test` (`id`, `name`, `email`) VALUES
(1, 'Chandan', 'chandan@gmail.com'),
(2, 'test', 'test@gmail.com');

-- --------------------------------------------------------

--
-- Table structure for table `trigr`
--

CREATE TABLE `trigr` (
  `tid` int(11) NOT NULL,
  `pid` int(11) NOT NULL,
  `email` varchar(50) NOT NULL,
  `name` varchar(50) NOT NULL,
  `action` varchar(50) NOT NULL,
  `timestamp` datetime NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

--
-- Dumping data for table `trigr`
--

INSERT INTO `trigr` (`tid`, `pid`, `email`, `name`, `action`, `timestamp`) VALUES
(10, 14, 'bharath@gmail.com', 'Bharath', 'PATIENT INSERTED', '2025-01-22 15:18:09'),
(11, 14, 'bharath@gmail.com', 'Bharath', 'PATIENT UPDATED', '2025-01-22 15:18:29'),
(12, 14, 'bharath@gmail.com', 'Bharath', 'PATIENT DELETED', '2025-01-22 15:41:48'),
(13, 15, 'akash@gmail.com', 'Akash', 'PATIENT INSERTED', '2025-01-22 15:43:02'),
(14, 15, 'akash@gmail.com', 'Akash', 'PATIENT UPDATED', '2025-01-22 15:43:11'),
(15, 16, 'akash@gmail.com', 'Akash', 'PATIENT INSERTED', '2025-01-22 15:43:37'),
(16, 16, 'akash@gmail.com', 'Akash', 'PATIENT UPDATED', '2025-01-22 15:43:49'),
(17, 17, 'bharath@gmail.com', 'Bharath', 'PATIENT INSERTED', '2025-01-22 15:44:41'),
(18, 17, 'bharath@gmail.com', 'Bharath', 'PATIENT UPDATED', '2025-01-22 15:44:52'),
(19, 17, 'bharath@gmail.com', 'Bharath', 'PATIENT UPDATED', '2025-01-22 15:44:59');

-- --------------------------------------------------------

--
-- Table structure for table `user`
--

CREATE TABLE `user` (
  `id` int(11) NOT NULL,
  `username` varchar(50) NOT NULL,
  `usertype` varchar(50) NOT NULL,
  `email` varchar(50) NOT NULL,
  `password` varchar(1000) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

--
-- Dumping data for table `user`
--

INSERT INTO `user` (`id`, `username`, `usertype`, `email`, `password`) VALUES
(13, 'chandan', 'Doctor', 'chandan@gmail.com', 'pbkdf2:sha256:150000$xAKZCiJG$...'),
(14, 'bharath', 'Patient', 'bharath@gmail.com', 'pbkdf2:sha256:150000$Yf51ilDC$...'),
(15, 'akash', 'Patient', 'akash@gmail.com', 'pbkdf2:sha256:150000$BeSHeRKV$...');

--
-- Indexes for dumped tables
--

ALTER TABLE `doctors` ADD PRIMARY KEY (`did`);
ALTER TABLE `patients` ADD PRIMARY KEY (`pid`);
ALTER TABLE `test` ADD PRIMARY KEY (`id`);
ALTER TABLE `trigr` ADD PRIMARY KEY (`tid`);
ALTER TABLE `user` ADD PRIMARY KEY (`id`), ADD UNIQUE KEY `email` (`email`);

--
-- AUTO_INCREMENT for dumped tables
--

ALTER TABLE `doctors` MODIFY `did` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=6;
ALTER TABLE `patients` MODIFY `pid` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=18;
ALTER TABLE `test` MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=12;
ALTER TABLE `trigr` MODIFY `tid` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=20;
ALTER TABLE `user` MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=16;

COMMIT;

/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
