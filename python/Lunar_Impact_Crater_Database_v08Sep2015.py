#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import csv
import math

#
# Database downloaded from
# https://www.lpi.usra.edu/scientific-databases/
#
csv_filename = '/home/hbr/tmp/Lunar_Impact_Crater_Database_v08Sep2015.csv'

def insert(row):
    x = math.radians(float(row[3]))
    y = math.radians(float(row[2]))
    cmd = 'INSERT INTO BodyFeatures (name,body,type,l,b) VALUES ('
    cmd += '"' + row[0] + '"' + ","
    cmd += "'moon',"
    cmd += "'crater',"
    cmd += str(x) + ','
    cmd += str(y)
    cmd += ');'
    print(cmd)

with open(csv_filename) as csv_file:
    reader = csv.reader(csv_file,delimiter=',')
    header = next(reader)
#    print(header)
    for row in reader:
        insert(row)
