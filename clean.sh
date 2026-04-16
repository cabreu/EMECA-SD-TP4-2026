#!/bin/zsh
#source ~/.zshrc

make clean TARGET=sky
make clean TARGET=native
make clean TARGET=z1
make clean TARGET=zoul

rm -r obj_*
rm contiki-sky.*
rm contiki-native.*
rm contiki-z1.*
rm contiki-zoul.*
rm symbols.*
rm *.sky
rm *.native
rm *.z1
rm *.zoul
rm *.co
