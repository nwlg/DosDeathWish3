import struct
import sys

def read_bmp_save_bitmap(input_bmp):
    try:
        with open(input_bmp, 'rb') as f:
            # Verificar firma BMP
            signature = f.read(2)
            if signature != b'BM':
                raise ValueError("No es un archivo BMP")
            
            # Leer offset de datos
            f.seek(10)
            data_offset = struct.unpack('<I', f.read(4))[0]
            
            # Leer ancho y alto
            f.seek(18)
            width = struct.unpack('<i', f.read(4))[0]
            height = struct.unpack('<i', f.read(4))[0]
            
            # Verificar bits por píxel
            f.seek(28)
            bpp = struct.unpack('<H', f.read(2))[0]
            if bpp != 8:
                raise ValueError("No es un BMP de 8 bits")
            
            # Determinar altura real y orden de filas
            if height < 0:
                actual_height = -height
                reverse_rows = False
            else:
                actual_height = height
                reverse_rows = True
            
            # Calcular tamaño de fila con relleno
            row_size = ((width + 3) // 4) * 4
            
            # Leer datos de píxeles
            f.seek(data_offset)
            all_pixel_data = f.read(row_size * actual_height)
            
            # Extraer índices en el orden correcto
            if reverse_rows:
                pixel_data = b''.join(all_pixel_data[i * row_size : i * row_size + width] for i in range(actual_height - 1, -1, -1))
            else:
                pixel_data = b''.join(all_pixel_data[i * row_size : i * row_size + width] for i in range(actual_height))
        
        # Generar nombre del archivo de salida
        output_raw = input_bmp.rsplit('.', 1)[0] + str(width) + 'x' + str(actual_height) + '.raw'
        
        # Guardar datos en el archivo de salida
        with open(output_raw, 'wb') as out:
            out.write(pixel_data)
        
        print(f"Datos de bitmap guardados en {output_raw} ({width}x{actual_height} píxeles)")
    
    except Exception as e:
        print(f"Error: {str(e)}")
        sys.exit(1)

if __name__ == "__main__":
    if len(sys.argv) != 2:
        print("Uso: python script.py <input.bmp>")
        sys.exit(1)
    
    input_file = sys.argv[1]
    read_bmp_save_bitmap(input_file)
