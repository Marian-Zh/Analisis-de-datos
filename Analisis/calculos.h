#ifndef CALCULOS_H
#define CALCULOS_H

// calculo de promedio de las 3 tasas
inline double calcularPromedio(double t1, double t2, double t3) {
    return (t1 + t2 + t3) / 3.0;
}

// calculo de capital final anual
inline double calcularAnual(double capitalInicial, double tasaAnual) {
    // capital * (1 + tasaAnual)
    return capitalInicial * (1 + tasaAnual);
}

// calculo de capital final trimestral
inline double calcularTrimestral(double capitalInicial, double tasaAnual) {
    double monto = capitalInicial;
    double tasaTrimestral = tasaAnual / 4.0;

    // interes compuesto 4 veces
    for (int i = 0; i < 4; i++) {
        monto = monto * (1 + tasaTrimestral);
    }

    return monto;
}

// calculo capital final por mes
inline double calcularMensual(double capitalInicial, double tasaAnual) {
    double monto = capitalInicial;
    double tasaMensual = tasaAnual / 12.0;

    // interes compuesto 12 veces
    for (int i = 0; i < 12; i++) {
        monto = monto * (1 + tasaMensual);
    }

    return monto;
}

#endif // CALCULOS_H
