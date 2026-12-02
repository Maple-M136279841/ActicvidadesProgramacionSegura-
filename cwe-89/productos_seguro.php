<?php
include_once('tienda.php');
?>
<!DOCTYPE html>
<html lang="en">

<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Tienda de productos de informática</title>
    <link href="https://cdn.jsdelivr.net/npm/bootstrap@5.3.2/dist/css/bootstrap.min.css" rel="stylesheet">
</head>

<body class="m-4">
    <h2>Tienda de productos de informática <small class="text-muted fs-5">Universidad Veracruzana</small></h2>
    <nav aria-label="breadcrumb">
        <ol class="breadcrumb">
            <li class="breadcrumb-item"><a href="index.php">Inicio</a></li>
            <li class="breadcrumb-item active" aria-current="page">Detalles</li>
        </ol>
    </nav>
    <?php
    /*
     * Version corregida de CWE-89 (SQL Injection).
     *
     * La version vulnerable (productos.php) concatenaba $_GET['id']
     * directamente dentro de la consulta SQL y la ejecutaba con
     * multi_query(), permitiendo tanto inyeccion basada en UNION (para leer
     * datos de otras tablas) como inyeccion de sentencias apiladas
     * (UPDATE/INSERT/DELETE/DROP separadas por ';').
     *
     * La correccion usa una SENTENCIA PREPARADA con un parametro enlazado
     * (bind_param). El valor de $_GET['id'] nunca se concatena como texto
     * SQL: se envia por separado al servidor de MySQL, que lo trata
     * siempre como un simple valor (entero), nunca como parte de la
     * sintaxis de la consulta. Esto neutraliza por completo tanto el
     * UNION SELECT como la inyeccion de sentencias apiladas, sin importar
     * que caracteres contenga la entrada.
     */
    $tienda = new Tienda();
    $mysqli = $tienda->obten_conexion();

    $consulta = 'SELECT * FROM producto WHERE id_fabricante = ?';
    $sentencia = $mysqli->prepare($consulta);
    $idFabricante = (int) $_GET['id'];
    $sentencia->bind_param('i', $idFabricante);
    $sentencia->execute();
    $resultado = $sentencia->get_result();

    echo "<h5>Productos del fabricante</h5>";
    echo '<p>La consulta devolvió ' . $resultado->num_rows . ' registros.</p>';

    $i = 0;
    echo '<table class="table table-sm table-striped table-bordered">';
    while ($fila = $resultado->fetch_assoc()) :
        if ($i == 0) {
            echo '<thead><tr>';
            foreach (array_keys($fila) as $columna) {
                echo "<th>" . htmlspecialchars($columna, ENT_QUOTES, 'UTF-8') . "</th>";
            }
            echo '</tr></thead><tbody>';
        }
        echo '<tr>';
        foreach ($fila as $dato) {
            echo "<td>" . htmlspecialchars((string) $dato, ENT_QUOTES, 'UTF-8') . "</td>";
        }
        echo '</tr>';
        $i++;
    endwhile;
    echo '</tbody></table>';
    $sentencia->close();
    ?>
</body>

</html>
