#!/bin/bash

# Verificar que se proporcionó un archivo BMP como argumento
if [ $# -ne 1 ]; then
    echo "Uso: $0 archivo.bmp"
    exit 1
fi

BMP_FILE="$1"
PALETTE_FILE="palette.bin"
BITMAP_FILE="bitmap.bin"

# Verificar que el archivo existe
if [ ! -f "$BMP_FILE" ]; then
    echo "El archivo $BMP_FILE no existe."
    exit 1
fi

# Usar Python para extraer la paleta y el bitmap
python3 - <<EOF
import struct

# Abrir el archivo BMP en modo binario
with open("$BMP_FILE", "rb") as f:
    # **Extraer la paleta**
    # La paleta comienza en el offset 0x36 (54 en decimal)
    f.seek(0x36)
    palette_data = f.read(1024)  # 256 entradas x 4 bytes = 1024 bytes

    # Escribir solo los bytes R, G, B (omitir el byte extra) en palette.bin
    with open("$PALETTE_FILE", "wb") as palette_file:
        for i in range(0, 1024, 4):
            # Desempaquetar los 4 bytes de cada entrada (B, G, R, 0)
            b, g, r, _ = struct.unpack("BBBB", palette_data[i:i+4])
            # Escribir en orden RGB (3 bytes por color)
            palette_file.write(struct.pack("BBB", r, g, b))

    # **Extraer y reordenar el bitmap**
    # Los datos del bitmap comienzan en el offset 0x436 (1078 en decimal)
    f.seek(0x12)
    f.seek(0x436)
    bitmap_data = f.read(320 * 200)  # 320 x 200 = 64,000 bytes

    # Escribir los datos con las filas invertidas en bitmap.bin
    with open("$BITMAP_FILE", "wb") as bitmap_file:
        # Invertir el orden: empezar desde la última fila (superior) hasta la primera (inferior)
        for i in range(199, -0, -1):
            start = i * 320  # Inicio de la fila
            end = start + 320  # Fin de la fila
            #bitmap_file.write(bitmap_data[start:end])

print("Archivos generados: $PALETTE_FILE y $BITMAP_FILE")
EOF

# Mensaje final
if [ $? -eq 0 ]; then
    echo "Archivos generados exitosamente: $PALETTE_FILE y $BITMAP_FILE"
else
    echo "Ocurrió un error al procesar el archivo."
    exit 1
fi

