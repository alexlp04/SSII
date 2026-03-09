# Compila y ejecuta ambos programas
all: SBR-FC

# Compilación de SBR-FC
SBR-FC: SBR-FC.cpp
	g++ -o SBR-FC SBR-FC.cpp

run-1: SBR-FC
	@echo "Ejecutando SBR-FC con BC-1.txt y BH-1.txt:"
	./SBR-FC FicherosPrueba/BC-1.txt FicherosPrueba/BH-1.txt

run-2e: SBR-FC
	@echo "Ejecutando SBR-FC con BC-2e.txt y BH-2e.txt:"
	./SBR-FC FicherosPrueba/BC-2.txt FicherosPrueba/BH-2e.txt

run-2m: SBR-FC
	@echo "Ejecutando SBR-FC con BC-2m.txt y BH-2m.txt:"
	./SBR-FC FicherosPrueba/BC-2.txt FicherosPrueba/BH-2m.txt

run-3: SBR-FC
	@echo "Ejecutando SBR-FC con BC-3.txt y BH-3.txt:"
	./SBR-FC FicherosPrueba/BC-3.txt FicherosPrueba/BH-3.txt

run-A:
	@echo "Ejecutando SBR-FC con BC-A.txt y BH-A.txt:"
	./SBR-FC FicherosPrueba/BC-A.txt FicherosPrueba/BH-A.txt

# Ejecución de ambos programas con los archivos de entrada
run-all: run-1 run-2e run-2m run-3 run-A

# Limpieza de archivos compilados y soluciones
clean:
	rm -f SBR-FC.exe
	rm -f Soluciones/*.txt


