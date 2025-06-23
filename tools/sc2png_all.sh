#!/bin/bash
for afile in `ls |grep -i .sc2`
do
	java -jar SC2ToBmp.jar ${afile}
done

