 <?php
 
 $int = intval(23.4232);
 if($int === 23){
     put_string("YOP\n");
 }else{}
 
 $int = "  2";
 $inv = intval($int);
  if($inv === 2){
     put_string("YOP\n");
 }else{}
$int = true;
$inv = intval($int);
  if($inv === false){
     put_string("false\n ");
 }else{
     put_string("true\n");
 }
 
 $str = "asd";
 $bool = boolval($str);
 if($bool === false){
     put_string("false\n");
 }else{
     put_string("trueB\n");
 }
 $str = "";
 $bool = boolval($str);
 if($bool === false){
     put_string("false\n");
 }else{
     put_string("trueB\n ");
 }
 
 $int = 22552;
 $stt = strval($int);
 put_string($stt,"\n");
 
 $dob = 1.24566;
 $stt = strval($dob);
 put_string($stt,"\n");
 
 $bool = true;
 $stt = strval($bool);
 put_string($stt,"\n");
 
 $bool = false;
 $stt = strval($bool);
 put_string($stt,"\n");
  
 $stt = "asdfgh";
 $int = strlen($stt);
 if($int === 6){
     put_string("6\n");
 }else{}
