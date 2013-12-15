<?php
$mystring = "abc";
$findme   = "a";

$get = get_substring($mystring, 1, 2);
put_string($get);

$s = "psdjkad45";
$sort = sort_string($s);
put_string($s, "\n");

$find = find_string($mystring, "b");
put_string($find, "\n");


?>