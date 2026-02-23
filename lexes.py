import os

def analizar_cadena(cadena):
    estado = 0
    i = 0
    n = len(cadena)

    if n == 0: return False

    # Autómata Finito
    while i < n:
        char = cadena[i]
        
        if estado == 0:
            if char.isalpha(): estado = 1 # Posible ID
            elif char.isdigit(): estado = 2 # Posible Entero
            elif char == '+': estado = 3 # Posible Suma o Incremento
            else: return False
            
        elif estado == 1: # Estado ID
            if not (char.isalnum()): return False
            
        elif estado == 2: # Estado ENTERO
            if not char.isdigit(): return False
            
        elif estado == 3: # Estado SUMA/INCREMENTO
            if char == '+': estado = 4 # Se volvió Incremento
            else: return False
            
        elif estado == 4: # Estado Final INCREMENTO (no debe venir nada más)
            return False
            
        i += 1

    # Verificación de estados de aceptación
    return estado in [1, 2, 3, 4]

def principal():
    nombre_archivo = 'entrada.txt'
    if not os.path.exists(nombre_archivo):
        print(f"Error: No se encuentra el archivo {nombre_archivo}")
        return

    with open(nombre_archivo, 'r') as f:
        lineas = f.readlines()

    for linea in lineas:
        cadena = linea.strip()
        if not cadena: continue
        
        resultado = "ACEPTA" if analizar_cadena(cadena) else "NO ACEPTA"
        print(f"Cadena '{cadena}': {resultado}")

if __name__ == "__main__":
    principal()