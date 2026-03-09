import csv
import subprocess
import re



#Fichero para automatizar la salida de los resultados y almacenarlos en un csv




# Patrón para capturar el número de jaques
patron_jaques = re.compile(r"con (\d+) jaques")

# Rango de reinas (comienza con 7)
n_reinas_list = [7, 8, 23, 28, 40, 41, 61, 68, 72, 73]

# Probabilidades de mutación a probar
probs = [0.05, 0.025, 0.01375, 0.0125]

# Diccionario para almacenar los resultados
resultados = {}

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
            return None

        # Buscar el número de jaques en la salida del programa
        match = patron_jaques.search(salida)
        if match:
            return int(match.group(1))  # Devolver el número de jaques
        else:
            print(f"No se encontraron jaques en la salida para N={n_reinas} y mutación={prob_mutacion_str}")
            return None
    except Exception as e:
        print(f"Excepción al ejecutar el comando: {' '.join(comando)}")
        print(e)
        return None

# Ejecutar el script para cada número de reinas y cada probabilidad
for n_reinas in n_reinas_list:
    resultados[n_reinas] = []
    for prob in probs:
        jaques = ejecutar_script(n_reinas, prob)
        if jaques is not None:
            resultados[n_reinas].append(jaques)
        else:
            resultados[n_reinas].append('N/A')  # Si no hay jaques, agregamos N/A

# Escribir los resultados en un archivo CSV
with open('resultados_reinas.csv', mode='w', newline='') as archivo_csv:
    escritor_csv = csv.writer(archivo_csv)
    
    # Escribir la cabecera con las probabilidades de mutación como columnas
    encabezado = ['N_Reinas'] + [f"Mut_{prob}" for prob in probs]
    escritor_csv.writerow(encabezado)
    
    # Escribir los datos, una fila por cada número de reinas
    for n_reinas, jaques in resultados.items():
        escritor_csv.writerow([n_reinas] + jaques)

print("Datos guardados en 'resultados_reinas.csv'")
