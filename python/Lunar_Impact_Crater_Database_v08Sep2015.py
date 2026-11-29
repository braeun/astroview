#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import csv
import math

csv_filename = '/home/hbr/tmp/Lunar_Impact_Crater_Database_v08Sep2015.csv'

modelid = 11 # APRACK (Mini-Rack)
responsibleid = 4 # Tobias Hoffmann
locationid = 108 # Lager Weiterstadt
statusid = 2 # frei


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
    # first data row contains some data which is equal for all rows
#    row = next(reader)
#    print(row)
#    insert(row)
    for row in reader:
        insert(row)
