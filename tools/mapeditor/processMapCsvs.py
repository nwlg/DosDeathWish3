#!/usr/bin/env python3

import csv
import sys

# Verificar que se proporcionen los argumentos correctos
if len(sys.argv) != 4:
    print("Uso: python processMapCsvs.py input1.csv input2.csv output.bin")
    exit(1)

# Obtener las rutas de los ficheros desde los argumentos
input1_path = sys.argv[1]
input2_path = sys.argv[2]
output_path = sys.argv[3]

# Leer el primer fichero CSV
with open(input1_path, 'r') as f1:
    reader1 = csv.reader(f1)
    data1 = list(reader1)

# Leer el segundo fichero CSV
with open(input2_path, 'r') as f2:
    reader2 = csv.reader(f2)
    data2 = list(reader2)

# Verificar que ambos ficheros tengan exactamente 24 filas
if len(data1) != 18 or len(data2) != 18:
    print("Error: file must have 24 rows")
    exit(1)

# Verificar que cada fila tenga exactamente 18 columnas
for row in data1 + data2:
    if len(row) != 24:
        print("Error: file must have 18 columns")
        exit(1)

# Abrir el fichero de salida en modo binario
with open(output_path, 'wb') as out_file:
    # Iterar sobre las filas de ambos ficheros simultáneamente
    for row1, row2 in zip(data1, data2):
        # Iterar sobre los valores de cada fila
        for val1, val2 in zip(row1, row2):
            try:
                # Convertir los valores a enteros
                val1 = int(val1)
                val2 = int(val2)
                # Verificar que los valores estén entre 0 y 15
                if not (0 <= val1 <= 15 and 0 <= val2 <= 15):
                    print("Error: values must be between 0 y 15")
                    exit(1)
                # Combinar los valores en un byte
                # val1 se desplaza 4 bits a la izquierda (parte alta)
                # val2 se queda como está (parte baja)
                combined_byte = (val1 << 4) | val2
                # Escribir el byte en el fichero binario
                out_file.write(bytes([combined_byte]))
            except ValueError:
                print("Error: No integer values was found!")
                exit(1)
