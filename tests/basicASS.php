<?php

function foo(){
    put_string("hello");
    return true;
}

$foo = 5;

if($foo > 2){
    put_string(true);
} else {
    put_string(false);
    foo();
}

while($bla > 2){
    put_string("bla?");
    while(5+ 6 > 7 / 2){
        put_string("do nothing!");
    }
}