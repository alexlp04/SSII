#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <cmath>
#include <algorithm>
#include <regex>

using namespace std;

// Definición del tipo de enlace (AND, OR, NONE)
enum TipoLink {
    AND, OR, NONE
};

// Estructura de hecho con id y nivel de certeza
struct Hecho {
    double certeza;
    string id;
};

// Estructura de regla, incluye id, condiciones, resultado, tipo de enlace y certeza
struct Rule {
    string id;
    vector<string> antecendentes;
    TipoLink link;
    string resultado;
    double certeza;
};

ofstream registroReglasAplicadas;
int precision = 1000;

double max(double a, double b) {
    return (a >= b) ? a : b;
}

double min(double a, double b) {
    return (a <= b) ? a : b;
}

double calcularValorCaso2a(double factorCertezaFinal, double factorLocal, double precision) {
    return round((factorCertezaFinal + factorLocal*(1-factorCertezaFinal))*precision) / precision;
}

double calcularValorCaso2b(double factorCertezaFinal, double factorLocal, double precision) {
    return round((factorCertezaFinal + factorLocal*(1+factorCertezaFinal))*precision) / precision ;
}

double calcularValorCaso2c(double factorCertezaFinal, double factorLocal, double precision) {
    return round(((factorCertezaFinal + factorLocal)/(1 - min(abs(factorCertezaFinal),abs(factorLocal))))*precision) / precision;
}

double calcularValorCaso3(Rule &rule, double factorLocal, double precision) {
    return round(rule.certeza * max(0, factorLocal) * precision) / precision;
}

// tratamiento de la meta con respecto al factor de certeza obtenido

void analisisCasos(double resultadoFC, string Meta)
{
 registroReglasAplicadas << endl << "Conclusión:" << endl;

    if (resultadoFC <= -0.75 && resultadoFC >= -1) {
        cout << "Podemos decir con casi total seguridad que " << Meta << " no ocurrirá." << endl;
        registroReglasAplicadas << "Estamos seguros en gran medida de que " << Meta << " no sucederá." << endl;
    } 
    else if (resultadoFC <= -0.65 && resultadoFC > -0.75) {
        cout << "Las evidencias indican claramente que " << Meta << " probablemente no sucederá." << endl;
        registroReglasAplicadas << "Las pruebas son claras y sugieren que " << Meta << " no se dará." << endl;
    } 
    else if (resultadoFC <= -0.5 && resultadoFC >= -0.64) {
        cout << "Aunque no es concluyente, existen indicios de que " << Meta << " no ocurrirá." << endl;
        registroReglasAplicadas << "No es definitivo, pero hay señales de que " << Meta << " podría no suceder." << endl;
    } 
    else if (resultadoFC < 0 && resultadoFC >= -0.49) {
        cout << "No hay suficiente evidencia para afirmar que " << Meta << " ocurrirá." << endl;
        registroReglasAplicadas << "La información no es clara, no se puede confirmar si " << Meta << " sucederá." << endl;
    } 
    else if (resultadoFC == 0) {
        cout << "No hay evidencia suficiente para determinar si " << Meta << " ocurrirá o no." << endl;
        registroReglasAplicadas << "La incertidumbre es completa; no hay información sobre " << Meta << "." << endl;
    } 
    else if (resultadoFC > 0 && resultadoFC <= 0.49) {
        cout << "Existe una pequeña evidencia de que " << Meta << " podría suceder." << endl;
        registroReglasAplicadas << "Hay una posibilidad limitada de que " << Meta << " ocurra." << endl;
    } 
    else if (resultadoFC >= 0.5 && resultadoFC < 0.64) {
        cout << "Aunque no es concluyente, hay indicios de que " << Meta << " podría suceder." << endl;
        registroReglasAplicadas << "Existen señales que sugieren que " << Meta << " podría darse." << endl;
    } 
    else if (resultadoFC >= 0.65 && resultadoFC < 0.75) {
        cout << "Las evidencias son sólidas y apuntan a que " << Meta << " probablemente ocurrirá." << endl;
        registroReglasAplicadas << "Las pruebas respaldan la probabilidad de que " << Meta << " suceda." << endl;
    } 
    else {
        cout << "Podemos afirmar con casi total seguridad que " << Meta << " ocurrirá." << endl;
        registroReglasAplicadas << "Se puede decir con mucha confianza que " << Meta << " se dará." << endl;
    }
}

void imprimirCC(vector<Rule> conjuntoConflicto){
    registroReglasAplicadas << "Conjunto conflicto: ";
    for(int i = 0; i < int(conjuntoConflicto.size()) - 1; i++)
    {
        registroReglasAplicadas << conjuntoConflicto[i].id << ", ";
    }
    registroReglasAplicadas << conjuntoConflicto[conjuntoConflicto.size()-1].id << endl;
}

// imprime los nombres de los antecedentes de la regla
void imprimirAntecedentes(Rule rule){
    registroReglasAplicadas << "\tLos antecedentes son : ";
    for(int i = 0; i < int(rule.antecendentes.size()) - 1; i++)
    {
        registroReglasAplicadas << rule.antecendentes[i] << ", ";
    }
    registroReglasAplicadas << rule.antecendentes[rule.antecendentes.size()-1] << endl;
}


void cargarBaseConocimiento(string BC, vector<Rule> &rules) {
  ifstream baseHecho(BC);
    int numRules;
    string line;
    baseHecho >> numRules;
    getline(baseHecho, line); 
    // Mientras no haya lineas vacias, sigue leyendo
    while (getline(baseHecho,line)){
        if (line != ""){
            Rule rule; string antecedente;
            istringstream lineaRegla(line);
            rule.link = TipoLink::NONE;
            getline(lineaRegla, rule.id, ':');
            while ((getline(lineaRegla >> ws, antecedente, ' ') && antecedente != "Entonces")){
                if  (antecedente != "Si" && antecedente != "o" && antecedente != "y" ){
                    rule.antecendentes.push_back(antecedente);
                } else {
                    if (antecedente == "o"){
                        rule.link = TipoLink::OR;
                    } else if (antecedente == "y"){
                        rule.link = TipoLink::AND;
                    }
                }
            }
            getline(lineaRegla, rule.resultado, ',');
            lineaRegla.ignore(4);
            lineaRegla >> rule.certeza;
            rules.push_back(rule);
        }
    }        
}

void cargarBaseHechos(string BH, vector<Hecho> &hechos, string &goal){
    ifstream baseHecho(BH);
    int numHechos; string line;
    baseHecho >> numHechos;
    getline(baseHecho, line);
    while(numHechos){
        getline(baseHecho, line);
        istringstream lineaHecho(line);
        Hecho hecho; string certeza;
        getline(lineaHecho, hecho.id, ',');
        lineaHecho.ignore(4);
        getline(lineaHecho, certeza, '\n');
        hecho.certeza = stod(certeza);
        hechos.push_back(hecho);
        numHechos--;    
    }
    getline(baseHecho, line);
    baseHecho >> goal;
}


bool contenida(string meta, vector<Hecho> BH, Hecho &HechoMeta){
    for (Hecho hecho : BH){
        if (hecho.id == meta){
            HechoMeta = hecho;
            return true;
        }
    }
    return false;
}

vector<Rule> equiparar(vector<Rule> baseConocimientos, string meta){
    vector<Rule> CC;
    for (Rule rule : baseConocimientos){
        if (rule.resultado == meta){
            CC.push_back(rule);
        }
    }
    imprimirCC(CC);    
    return CC;
}

vector<string> extraerAntecedentes(Rule rule){
    imprimirAntecedentes(rule);
    return rule.antecendentes;
}

string seleccionarMeta(vector<string> nuevasMetas){
    string nuevaMeta = nuevasMetas.back();
    registroReglasAplicadas << "\tLa nueva meta es: " << nuevaMeta << endl;
    return nuevaMeta;
}

void eliminar(vector<Rule> &CC){
    registroReglasAplicadas << "Regla a aplicar: " << CC.back().id << endl;
    CC.pop_back();
}

/*
función VERIFICAR
    Verificado=Falso;
    si Contenida(Meta,BH) entonces devolver “Verdadero”;
    si no
        CC=Equiparar(Consecuentes(BC),Meta);
        mientras NoVacio(CC) y No(Verificado) hacer
            R=Resolver(CC);
            Eliminar(R,CC);
            NuevasMetas=ExtraerAntecedentes(R);
            Verificado=Verdadero;
                mientras noVacio(NuevasMetas) y Verificado hacer
                    Nmet=SeleccionarMeta(NuevasMetas);
                    Eliminar(NMet,NuevasMetas);
                    Verificado=VERIFICAR(NMet,BH);
                si Verificado entonces Añadir(Meta,BH);
        devolver(Verificado);
*/

double verificar(string meta, vector<Hecho> &BH, vector<Rule> baseConocimientos){
    double factorCertezaFinal = 0; 
    Hecho hechoMeta;
    if (contenida(meta, BH, hechoMeta)){
        return hechoMeta.certeza;
    } else {
        vector<Rule> conjuntoConflicto = equiparar(baseConocimientos, meta);
        int tamCC = conjuntoConflicto.size();
        while (!conjuntoConflicto.empty()){
            Rule rule = conjuntoConflicto.back(); 
            eliminar(conjuntoConflicto);
            vector<string> newGoals = extraerAntecedentes(rule);
            double factorLocal = 0; bool isFirst = true;
            while (!newGoals.empty() ){
                string nuevaMeta = seleccionarMeta(newGoals);
                newGoals.pop_back(); 
                double factorLocal2 = verificar(nuevaMeta, BH, baseConocimientos);
                if (isFirst){
                    factorLocal = factorLocal2;
                    isFirst = false;
                } else {
                    if (rule.link == TipoLink::AND){
                        registroReglasAplicadas << "\tCaso 1: " <<  min(factorLocal, factorLocal2) << endl;
                        factorLocal = min(factorLocal, factorLocal2);
                    } else if (rule.link == TipoLink::OR){
                        registroReglasAplicadas << "\tCaso 1: " <<  max(factorLocal, factorLocal2) << endl;
                        factorLocal = max(factorLocal, factorLocal2);
                    }
                }
            }
            factorLocal = calcularValorCaso3(rule, factorLocal, precision);
            registroReglasAplicadas << "\tCaso 3: "  << factorLocal << endl;
            if (tamCC > 1){
                if (factorCertezaFinal >= 0 && factorLocal >= 0){
                    factorCertezaFinal = calcularValorCaso2a(factorCertezaFinal, factorLocal, precision); 
                    registroReglasAplicadas << "\tCaso 2 añadiendo a la meta " << meta << " el resultado de " << rule.id << ":  " << factorCertezaFinal << endl;
                } else if (factorCertezaFinal <= 0 && factorLocal <= 0){
                    factorCertezaFinal = calcularValorCaso2b(factorCertezaFinal, factorLocal, precision);
                    registroReglasAplicadas << "\tCaso 2 añadiendo a la meta " << meta << " el resultado de " << rule.id << ":  " << factorCertezaFinal << endl;
                } else {
                    factorCertezaFinal = calcularValorCaso2c(factorCertezaFinal, factorLocal, precision);
                    registroReglasAplicadas << "\tCaso 2 añadiendo a la meta " << meta << " el resultado de " << rule.id << ":  " << factorCertezaFinal << endl;
                }
            } else {
                factorCertezaFinal = factorLocal;
            }       
        }
    }
    hechoMeta.id = meta;  
    hechoMeta.certeza = factorCertezaFinal;
    BH.push_back(hechoMeta);
    registroReglasAplicadas << "Hecho añadido: " << meta << " con factor de certeza: " << factorCertezaFinal << endl;
    return factorCertezaFinal;
}

/*
función ENCADENAMIENTO-HACIA-ATRAS
    BH=HechosIniciales;
    si Verificar(Meta,BH) entonces devolver “exito’’;
    si no devolver “fracaso”;
*/
void encadenamientoHaciaAtras(vector<Rule> &baseConocimientos, vector<Hecho> &baseHechos, string meta){
    double resultadoFC = verificar(meta, baseHechos, baseConocimientos);
    analisisCasos(resultadoFC, meta);
}

int main(int argc, char* argv[]) {
    // Validar que al menos hay dos argumentos (BC y al menos un BH)
    if (argc < 3) {
        cout << "Uso: " << argv[0] << " BC BH1 [BH2 ... BHn]" << endl;
        return 1;
    }

    // Asignar la base de conocimientos (primer argumento)
    string bcFileName = string(argv[1]);
    // Expresión regular para capturar el caso desde los nombres BH
    regex re("BH-([^.]+)\\.txt");

    // Iterar sobre cada archivo BH
    for (int i = 2; i < argc; ++i) {
        string bhFileName = string(argv[i]);
        smatch match;
        if (regex_search(bhFileName, match, re) && match.size() > 1) {
            string caseName = match.str(1); // Captura el nombre del caso
            cout << "Caso extraído: " << caseName << endl;

            // Generar el nombre del archivo de log
            string nombreArchivoLog = "Soluciones\\Solucion Caso " + caseName + ".txt";
            // Abrir archivo de log
            registroReglasAplicadas.open(nombreArchivoLog);

            // Escribir encabezado en el archivo de log
            registroReglasAplicadas << "Base de conocimientos: " << bcFileName
                                    << " Base de hechos: " << bhFileName << endl
                                    << endl;

            // Cargar reglas y hechos
            vector<Rule> reglas;
            vector<Hecho> hechos;
            string meta;

            cargarBaseConocimiento(string(argv[1]), reglas);
            cargarBaseHechos(string(argv[i]), hechos, meta);
            // Ejecutar encadenamiento hacia atrás
            encadenamientoHaciaAtras(reglas, hechos, meta);

            // Cerrar archivo de log
            registroReglasAplicadas.close();
        } else {
            cout << "Error en el nombre del archivo de hechos: " << bhFileName << endl;
        }
    }

    return 0;
}
