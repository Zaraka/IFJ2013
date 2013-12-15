<?php
while ($str2 !== "abcdefgh") {
$x = put_string("Spatne zadana posloupnost, zkuste znovu:\n");
$str1 = get_string();
$str2 = sort_string($str1);
}
?>