#include <iostream>
#include <string>
#include "calculos.h"

using namespace std;

int main(){

    // 1. Declaración de variables
    double capitalInicial;
    double tasasProv[3], tasasNac[3], tasasHip[3];
    string nombresBancos[3] = {"Banco Provincia", "Banco Nacion", "Banco Hipotecario"};
    bool hayEmpate = false;

    // Variables para guardar los 9 resultados
    double resProv[3], resNac[3], resHip[3]; // [0]Anual, [1]Trim, [2]Mensual

    // Variables para encontrar la mejor opcion
    double maxRendimiento = 0.0;
    string mejorBanco = "";
    string mejorModalidad = "";

    // 2. ENTRADA DE DATOS (10 DATOS)
    cout << "*** Simulador de Inversion en Plazos Fijos ***" << endl << endl;
    cout << "Por favor, ingrese el capital inicial a invertir: $";
    cin >> capitalInicial;

    cout << "---------------------------------------------------------------------------" << endl;

    cout << "\nIngrese las tasas ANUALES de los ultimos 3 anios por favor"<< endl;

    // Pedir tasas Banco Provincia
    cout << "\n--- Banco Provincia ---" << endl;
    for(int i = 0; i < 3; i++) {
        cout << "Tasa anio " << (i + 1) << ": ";
        cin >> tasasProv[i];
        tasasProv[i] = tasasProv[i] / 100.0;
    }

    // Pedir tasas Banco Nacion
    cout << "\n--- Banco Nacion ---" << endl;
    for(int i = 0; i < 3; i++) {
        cout << "Tasa anio " << (i + 1) << ": ";
        cin >> tasasNac[i];
        tasasNac[i] = tasasNac[i] / 100.0;
    }

    // Pedir tasas Banco Hipotecario
    cout << "\n--- Banco Hipotecario ---" << endl;
    for(int i = 0; i < 3; i++) {
        cout << "Tasa anio " << (i + 1) << ": ";
        cin >> tasasHip[i];
        tasasHip[i] = tasasHip[i] / 100.0;
    }

    // --- 3. PROCESAMIENTO (USANDO CALCULOS.H) ---
    double promProv = calcularPromedio(tasasProv[0], tasasProv[1], tasasProv[2]);
    resProv[0] = calcularAnual(capitalInicial, promProv);
    resProv[1] = calcularTrimestral(capitalInicial, promProv);
    resProv[2] = calcularMensual(capitalInicial, promProv);

    // BANCO NACION
    double promNac = calcularPromedio(tasasNac[0], tasasNac[1], tasasNac[2]);
    resNac[0] = calcularAnual(capitalInicial, promNac);
    resNac[1] = calcularTrimestral(capitalInicial, promNac);
    resNac[2] = calcularMensual(capitalInicial, promNac);

    // BANCO HIPOTECARIO
    double promHip = calcularPromedio(tasasHip[0], tasasHip[1], tasasHip[2]);
    resHip[0] = calcularAnual(capitalInicial, promHip);
    resHip[1] = calcularTrimestral(capitalInicial, promHip);
    resHip[2] = calcularMensual(capitalInicial, promHip);

    // COMPROBAMOS SI LOS PROMEDIOS SON IGUALES O DIFERENTES
    if (promProv == promNac && promNac == promHip) {
        hayEmpate = true;
    }

    // --- 4. REPORTE DE RESULTADOS ---
    cout << "\n\n--- REPORTE DE SIMULACION ---" << endl;

    cout.setf(ios::fixed); // Con esta linea forzamos al cout a mostrar numeros fijos sin la "notación científica"
    cout.precision(2); // Con esta linea solo se mostrarán 2 decimales en los resultados

    cout << "Capital Inicial Invertido: $" << capitalInicial << endl;

    cout << "\n--- Resultados Banco Provincia (Tasa Promedio: " << promProv * 100 << "%) ---" << endl;
    cout << "Modalidad Anual:       $" << resProv[0] << endl;
    cout << "Modalidad Trimestral:  $" << resProv[1] << endl;
    cout << "Modalidad Mensual:     $" << resProv[2] << endl;

    cout << "\n--- Resultados Banco Nacion (Tasa Promedio: " << promNac * 100 << "%) ---" << endl;
    cout << "Modalidad Anual:       $" << resNac[0] << endl;
    cout << "Modalidad Trimestral:  $" << resNac[1] << endl;
    cout << "Modalidad Mensual:     $" << resNac[2] << endl;

    cout << "\n--- Resultados Banco Hipotecario (Tasa Promedio: " << promHip * 100 << "%) ---" << endl;
    cout << "Modalidad Anual:       $" << resHip[0] << endl;
    cout << "Modalidad Trimestral:  $" << resHip[1] << endl;
    cout << "Modalidad Mensual:     $" << resHip[2] << endl;

    // --- 5. LOGICA PARA ENCONTRAR LA MEJOR OPCION ---

    // Empezamos asumiendo que el primero es el mejor
    maxRendimiento = resProv[0];
    mejorBanco = nombresBancos[0];
    mejorModalidad = "Anual";

    // Revisamos los otros del Provincia
    if (resProv[1] > maxRendimiento) {
        maxRendimiento = resProv[1];
        mejorModalidad = "Trimestral";
    }

    if (resProv[2] > maxRendimiento) {
        maxRendimiento = resProv[2];
        mejorModalidad = "Mensual";
    }

    // Revisamos los del Nacion
    if (resNac[0] > maxRendimiento) {
        maxRendimiento = resNac[0];
        mejorBanco = nombresBancos[1];
        mejorModalidad = "Anual";
    }

    if (resNac[1] > maxRendimiento) {
        maxRendimiento = resNac[1];
        mejorBanco = nombresBancos[1];
        mejorModalidad = "Trimestral";
    }

    if (resNac[2] > maxRendimiento) {
        maxRendimiento = resNac[2];
        mejorBanco = nombresBancos[1];
        mejorModalidad = "Mensual";
    }

    // Revisamos los del Hipotecario
    if (resHip[0] > maxRendimiento) {
        maxRendimiento = resHip[0];
        mejorBanco = nombresBancos[2];
        mejorModalidad = "Anual";
    }

    if (resHip[1] > maxRendimiento) {
        maxRendimiento = resHip[1];
        mejorBanco = nombresBancos[2];
        mejorModalidad = "Trimestral";
    }

    if (resHip[2] > maxRendimiento) {
        maxRendimiento = resHip[2];
        mejorBanco = nombresBancos[2];
        mejorModalidad = "Mensual";
    }

    // --- 6. CONCLUSION FINAL ---

    cout << "\n\n--- CONCLUSION DE LA INVERSION ---" << endl;

    // Si hay empate, mostramos el mensaje especial
    if (hayEmpate == true) {
        cout << "Los 3 bancos ofrecen la misma tasa promedio (" << promProv * 100 << "%)." << endl;
        cout << "Cualquiera de los 3 es optimo para la inversion." << endl;
        cout << "La mejor modalidad calculada es: " << mejorModalidad << endl;
        cout << "Capital Final: $" << maxRendimiento << endl;
        cout << "Ganancia Neta: $" << (maxRendimiento - capitalInicial) << endl;
    }
    else {
        cout << "La opcion MAS RENTABLE es:" << endl;
        cout << "Banco: " << mejorBanco << endl;
        cout << "Modalidad: " << mejorModalidad << endl;
        cout << "Capital Final: $" << maxRendimiento << endl;
        cout << "Ganancia Neta: $" << (maxRendimiento - capitalInicial) << endl;
    }

    cin.get();
    return 0;
}
