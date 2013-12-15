<?php
$mystring = "abc";
$findme   = "a";

put_string($mystring, "\n");
put_string($findme, "\n");

$get = get_substring($mystring, 1, 2);
put_string($get, "\n");

$s = "psdjkad45";
$sort = sort_string($s);
put_string($s, "\n");

$find = find_string($mystring, "b");
put_string($find, "\n");

$hello = get_string();
put_string($hello);

?>