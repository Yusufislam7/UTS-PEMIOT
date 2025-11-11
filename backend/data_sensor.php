<?php
header("Content-Type: application/json; charset=UTF-8");

// === KONEKSI KE DATABASE ===
$servername = "localhost";
$username = "root"; // default user Laragon
$password = "";     // default password kosong
$dbname = "iotdb";

$conn = new mysqli($servername, $username, $password, $dbname);
if ($conn->connect_error) {
  echo json_encode(["status" => "error", "message" => "Koneksi gagal: " . $conn->connect_error]);
  exit;
}

// === QUERY DATA DARI TABEL ===
$sql = "SELECT id, suhu, humidity, lux, timestamp FROM data_sensor ORDER BY id DESC";
$result = $conn->query($sql);

$data = [];
while ($row = $result->fetch_assoc()) {
  $data[] = $row;
}

// === OUTPUT JSON ===
echo json_encode($data, JSON_PRETTY_PRINT);

$conn->close();
?>
