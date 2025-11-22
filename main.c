#include <stdio.h>
#include "horario.h"

void agregarHorarioTest() {
    agregarHorario(0);
    consultarHorarios(0);
}

void modificarHorarioTest() {
    modificarHorario(0);
    consultarHorarios(0);
}

void eliminarHorarioTest() {
    eliminarHorario(0);
    consultarHorarios(0);
}

void armarHorarioAlumnoTest() {
    armarHorarioAlumno();
    mostrarHorarioAlumno();
}

int main() {
    login();
    // Puedes probar las funciones específicas comentando login() y descomentando las siguientes líneas
    // agregarHorarioTest();
    // modificarHorarioTest();
    // eliminarHorarioTest();
    // armarHorarioAlumnoTest();

    return 0;
}
