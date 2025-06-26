#!/bin/bash
FULLPATH=$1
for afile in `ls $FULLPATH |grep -i .sc2`
do
	java -jar SC2ToBmp.jar $FULLPATH/${afile}
done

