<?php
include 'database.php';
$sql = "SELECT muid, dt_start FROM sessions ORDER BY dt_start DESC LIMIT 1";
$res = $db->query($sql);
if ($row = $res->fetch(PDO::FETCH_ASSOC)) echo $row['muid'];
?>
