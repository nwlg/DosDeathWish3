input_file = 'palette.gpl'
output_file = 'output_palette.gpl'

with open(input_file, 'r') as f:
    lines = f.readlines()

with open(output_file, 'w') as f:
    f.write('GIMP Palette\n')
    f.write('Name: ConvertedPalette\n')
    f.write('Columns: 0\n')
    f.write('#\n')
    for line in lines:
        line = line.strip()
        if line.startswith('#') and len(line) == 7:
            hex_color = line[1:]
            r = int(hex_color[0:2], 16)
            g = int(hex_color[2:4], 16)
            b = int(hex_color[4:6], 16)
            f.write(f'{r:3d} {g:3d} {b:3d} Color_{hex_color}\n')
            
