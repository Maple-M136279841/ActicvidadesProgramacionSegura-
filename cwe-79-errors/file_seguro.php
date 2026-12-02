<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Acerca de</title>
    <link href="https://cdn.jsdelivr.net/npm/bootstrap@5.3.2/dist/css/bootstrap.min.css" rel="stylesheet">
</head>
<body class="m-4">
    <h2>Programación Segura <small class="text-muted fs-5">Universidad Veracruzana</small></h2>
    <div class="container">
        <?php
        /*
         * Version corregida de CWE-79 (Improper Neutralization of Input
         * During Web Page Generation mediante mensajes de error).
         *
         * La version vulnerable:
         *   1. Dejaba habilitado display_errors / error_reporting(E_ALL),
         *      por lo que cualquier PHP Notice/Warning (por ejemplo, al
         *      acceder con una llave de arreglo que no existe) se imprimia
         *      tal cual en el HTML de salida, revelando la ruta absoluta
         *      del servidor y, sobre todo, SIN codificar la entrada del
         *      usuario: si $_GET['index'] contenia HTML/JavaScript, ese
         *      codigo se insertaba literalmente en la pagina (XSS reflejado).
         *
         * La correccion:
         *   1. Se deshabilitan los errores visibles en pantalla
         *      (display_errors = 0) y se registran en un log, nunca en la
         *      respuesta HTTP.
         *   2. Se valida que la llave exista en el arreglo ANTES de usarla,
         *      evitando el propio aviso "Undefined array key".
         *   3. Toda entrada del usuario que se vaya a imprimir se neutraliza
         *      con htmlspecialchars(), de modo que <script>, <s>, etc. se
         *      muestren como texto plano y nunca se ejecuten como HTML/JS.
         */
        ini_set('display_errors', 0);
        ini_set('log_errors', 1);
        error_reporting(E_ALL);

        if (isset($_GET['index'])) {
            $array = array(
                1 => 'archivo1.txt',
                2 => 'archivo2.txt',
                3 => 'archivo3.txt',
            );
            $indice = $_GET['index'];
            if (array_key_exists($indice, $array)) {
                echo "<p>El archivo solicitado es <strong>" . htmlspecialchars($array[$indice], ENT_QUOTES, 'UTF-8') . "</strong></p>";
            } else {
                echo "<p>Índice de archivo no válido.</p>";
            }
            echo '<a href="file_seguro.php">Regresar</a>';
        } else {
            echo "Escoja un archivo a leer:</p>";
            echo '<ul>
        <li><a href="file_seguro.php?index=1">Archivo 1</a></li>
        <li><a href="file_seguro.php?index=2">Archivo 2</a></li>
        <li><a href="file_seguro.php?index=3">Archivo 3</a></li>
        </ul>';
        }
        ?>
    </div>
</body>
</html>
