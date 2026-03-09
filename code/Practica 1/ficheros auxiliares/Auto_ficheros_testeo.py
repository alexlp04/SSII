import os
import subprocess
import re

# Patrón para capturar el número de jaques
patron_jaques = re.compile(r"con (\d+) jaques")

# Rango de reinas (comienza con 7)
n_reinas_list = [7, 8, 23, 28, 40, 41, 61, 68, 72, 73]

# Probabilidades de mutación a probar
probs = [0.05, 0.025, 0.01375, 0.0125]

# Directorio donde se guardarán los archivos
directorio_salida = 'Ficheros testeo'

# Crear el directorio si no existe
os.makedirs(directorio_salida, exist_ok=True)

def ejecutar_script(n_reinas, prob_mutacion):
    # Convertir la probabilidad de mutación a cadena con coma como separador decimal
    prob_mutacion_str = str(prob_mutacion).replace('.', ',')
    cruzamiento_str = '0,85'  # Fijamos este valor con coma como separador decimal
  
    # Construir el comando como una lista de parámetros
    comando = ['./ssii.exe', str(n_reinas), '100', '10000', 'TOUR', 'ONEP', 'FLIP', cruzamiento_str, prob_mutacion_str]
    
    try:
        # Ejecutamos el comando directamente usando subprocess
        resultado = subprocess.run(comando, capture_output=True, text=True)
        salida = resultado.stdout
        error = resultado.stderr
        
        # Imprimir la salida completa para depurar
        print(f"Salida para N={n_reinas}, Mutación={prob_mutacion_str}:\n{salida}")
        print(f"Error (si hay alguno):\n{error}")
        
        if error:
            print(f"Error al ejecutar el comando: {error}")
            return None, salida  # Retornar salida también

        # Buscar el número de jaques en la salida del programa
        match = patron_jaques.search(salida)
        if match:
            return int(match.group(1)), salida  # Devolver el número de jaques y la salida
        else:
            print(f"No se encontraron jaques en la salida para N={n_reinas} y mutación={prob_mutacion_str}")
            return None, salida  # Retornar salida sin número de jaques
    except Exception as e:
        print(f"Excepción al ejecutar el comando: {' '.join(comando)}")
        print(e)
        return None, ""  # Retornar cadena vacía en caso de error

# Ejecutar el script para cada número de reinas
for n_reinas in n_reinas_list:
    mejor_solucion = None
    mejor_salida = ""  # Variable para almacenar la salida correspondiente de la mejor solución
    mejor_jaques = float('inf')  # Inicializa el mejor número de jaques como infinito

    for prob in probs:
        jaques, salida = ejecutar_script(n_reinas, prob)
        
        # Guardar la salida y resultados de la mejor solución
        if jaques is not None:
            # Compara con el mejor número de jaques encontrado
            if jaques < mejor_jaques:
                mejor_jaques = jaques
                mejor_solucion = jaques  # Actualiza el mejor número de jaques
                mejor_salida = salida  # Guarda la salida correspondiente a la mejor solución

    # Escribir la mejor solución en un archivo de texto
    if mejor_solucion is not None:
        # Crear la ruta completa del archivo en el directorio de salida
        ruta_archivo = os.path.join(directorio_salida, f'validacion_{n_reinas}.txt')
        with open(ruta_archivo, mode='w') as archivo_txt:
            archivo_txt.write(f"Resultados para N_Reinas = {n_reinas}\n")
            archivo_txt.write(f"Mejor solución: {mejor_solucion} jaques\n")
            archivo_txt.write(f"Salida correspondiente:\n{mejor_salida}\n")

print(f"Datos guardados en la carpeta '{directorio_salida}' correspondientes a cada N_Reinas.")
