<?php

include 'database.php';

$sessionMUID = $_GET['sessionMUID'] ?? null;
if ($sessionMUID)
{
   try
   {
      $stmt = $db->prepare('UPDATE sessions SET archive = NOT archive WHERE muid = :id');
      $stmt->execute([':id' => $sessionMUID]);
      echo json_encode(['success' => true]);
   }
   catch (Exception $e)
   {
      http_response_code(500);
      echo json_encode(['success' => false, 'error' => $e->getMessage()]);
   }
}
else echo json_encode(['success' => false]);

?>

