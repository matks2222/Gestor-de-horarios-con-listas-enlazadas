#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "horario.h"

Horario *grupos[5] = {NULL, NULL, NULL, NULL, NULL};
Usuario usuarios[5] = {
    {"admin", "admin123", "Admin User", "Administrador"},
    {"alumno1", "pass1", "Alumno Uno", "Alumno"},
    {"alumno2", "pass2", "Alumno Dos", "Alumno"},
    {"alumno3", "pass3", "Alumno Tres", "Alumno"},
    {"admin2", "admin234", "Admin Dos", "Administrador"}
};

Horario *horarioAlumno = NULL;

void login() {
    char username[50], password[50];
    int i, usuarioValido = 0;
    Usuario usuarioActual;

    while (!usuarioValido) {
        printf("Ingrese su nombre de usuario: ");
        scanf("%s", username);
        printf("Ingrese su contraseña: ");
        scanf("%s", password);

        for (i = 0; i < 5; i++) {
            if (strcmp(username, usuarios[i].username) == 0 && strcmp(password, usuarios[i].password) == 0) {
                usuarioActual = usuarios[i];
                usuarioValido = 1;
                break;
            }
        }

        if (!usuarioValido) {
            printf("Usuario o contraseña incorrecta. Intente de nuevo.\n");
        }
    }

    printf("Bienvenido, %s\n", usuarioActual.nombreCompleto);
    mostrarMenu(usuarioActual.tipoUsuario);
}

void mostrarMenu(char *tipoUsuario) {
    int opcion, grupo;

    if (strcmp(tipoUsuario, "Administrador") == 0) {
        while (1) {
            printf("\nMenu Administrador:\n");
            printf("1. Agregar un horario\n");
            printf("2. Modificar un horario\n");
            printf("3. Eliminar un horario\n");
            printf("4. Consultar horarios\n");
            printf("5. Salir\n");
            printf("Seleccione una opcion: ");
            scanf("%d", &opcion);

            if (opcion == 5) {
                salir();
                break;
            }

            printf("Seleccione el grupo (1-5): ");
            scanf("%d", &grupo);

            if (grupo < 1 || grupo > 5) {
                printf("Grupo invalido.\n");
                continue;
            }

            switch (opcion) {
                case 1:
                    agregarHorario(grupo - 1);
                    break;
                case 2:
                    modificarHorario(grupo - 1);
                    break;
                case 3:
                    eliminarHorario(grupo - 1);
                    break;
                case 4:
                    consultarHorarios(grupo - 1);
                    break;
                default:
                    printf("Opcion invalida.\n");
            }
        }
    } else if (strcmp(tipoUsuario, "Alumno") == 0) {
        while (1) {
            printf("\nMenu Alumno:\n");
            printf("1. Armar horario de clases\n");
            printf("2. Eliminar horario\n");
            printf("3. Salir\n");
            printf("Seleccione una opcion: ");
            scanf("%d", &opcion);

            switch (opcion) {
                case 1:
                    armarHorarioAlumno();
                    break;
                case 2:
                    eliminarHorarioAlumno();
                    break;
                case 3:
                    salir();
                    break;
                default:
                    printf("Opcion invalida.\n");
            }
        }
    }
}

int horarioExiste(int grupo, char *horaInicial, char *horaFinal) {
    Horario *temp = grupos[grupo];

    while (temp != NULL) {
        if (strcmp(temp->horaInicial, horaInicial) == 0 && strcmp(temp->horaFinal, horaFinal) == 0) {
            return 1;
        }
        temp = temp->siguiente;
    }

    return 0;
}

void agregarHorario(int grupo) {
    Horario *nuevoHorario = (Horario *)malloc(sizeof(Horario));
    Horario *temp = grupos[grupo];

    printf("Ingrese el nombre de la clase: ");
    scanf("%s", nuevoHorario->nombreClase);
    printf("Ingrese la hora inicial (HH:MM): ");
    scanf("%s", nuevoHorario->horaInicial);
    printf("Ingrese la hora final (HH:MM): ");
    scanf("%s", nuevoHorario->horaFinal);

    if (horarioExiste(grupo, nuevoHorario->horaInicial, nuevoHorario->horaFinal)) {
        printf("Error: Ya existe un horario en ese intervalo de tiempo.\n");
        free(nuevoHorario);
        return;
    }

    printf("Ingrese el grupo: ");
    scanf("%s", nuevoHorario->grupo);
    printf("Ingrese el nombre del profesor: ");
    scanf("%s", nuevoHorario->profesor);

    nuevoHorario->siguiente = NULL;

    if (temp == NULL) {
        grupos[grupo] = nuevoHorario;
    } else {
        while (temp->siguiente != NULL) {
            temp = temp->siguiente;
        }
        temp->siguiente = nuevoHorario;
    }

    printf("Horario agregado con exito.\n");
}

void modificarHorario(int grupo) {
    char nombreClase[50];
    Horario *temp = grupos[grupo];
    int encontrado = 0;

    printf("Ingrese el nombre de la clase que desea modificar: ");
    scanf("%s", nombreClase);

    while (temp != NULL) {
        if (strcmp(temp->nombreClase, nombreClase) == 0) {
            encontrado = 1;
            printf("Ingrese el nuevo nombre de la clase: ");
            scanf("%s", temp->nombreClase);
            printf("Ingrese la nueva hora inicial: ");
            scanf("%s", temp->horaInicial);
            printf("Ingrese la nueva hora final: ");
            scanf("%s", temp->horaFinal);
            printf("Ingrese el nuevo grupo: ");
            scanf("%s", temp->grupo);
            printf("Ingrese el nuevo nombre del profesor: ");
            scanf("%s", temp->profesor);
            printf("Horario modificado con exito.\n");
            break;
        }
        temp = temp->siguiente;
    }

    if (!encontrado) {
        printf("Horario no encontrado.\n");
    }
}

void eliminarHorario(int grupo) {
    char nombreClase[50];
    Horario *temp = grupos[grupo];
    Horario *prev = NULL;
    int encontrado = 0;

    printf("Ingrese el nombre de la clase que desea eliminar: ");
    scanf("%s", nombreClase);

    while (temp != NULL) {
        if (strcmp(temp->nombreClase, nombreClase) == 0) {
            encontrado = 1;
            if (prev == NULL) {
                grupos[grupo] = temp->siguiente;
            } else {
                prev->siguiente = temp->siguiente;
            }
            free(temp);
            printf("Horario eliminado con exito.\n");
            break;
        }
        prev = temp;
        temp = temp->siguiente;
    }

    if (!encontrado) {
        printf("Horario no encontrado.\n");
    }
}

void consultarHorarios(int grupo) {
    Horario *temp = grupos[grupo];

    printf("Horarios del grupo %d:\n", grupo + 1);
    while (temp != NULL) {
        printf("Nombre de la clase: %s\n", temp->nombreClase);
        printf("Hora inicial: %s\n", temp->horaInicial);
        printf("Hora final: %s\n", temp->horaFinal);
        printf("Grupo: %s\n", temp->grupo);
        printf("Profesor: %s\n\n", temp->profesor);
        temp = temp->siguiente;
    }
}

int horarioAlumnoExiste(char *horaInicial, char *horaFinal) {
    Horario *temp = horarioAlumno;

    while (temp != NULL) {
        if (strcmp(temp->horaInicial, horaInicial) == 0 && strcmp(temp->horaFinal, horaFinal) == 0) {
            return 1;
        }
        temp = temp->siguiente;
    }

    return 0;
}

int horarioAlumnoCompleto() {
    Horario *temp = horarioAlumno;
    int contador = 0;

    while (temp != NULL) {
        contador++;
        temp = temp->siguiente;
    }

    return (contador >= 4);
}

void armarHorarioAlumno() {
    int grupo;
    char horaInicial[10], horaFinal[10];
    Horario *nuevoHorario;
    char continuar = 's';

    while (continuar == 's') {
        if (horarioAlumnoCompleto()) {
            printf("Su horario está completo.\n");
            break;
        }

        printf("Seleccione el grupo (1-5): ");
        scanf("%d", &grupo);

        if (grupo < 1 || grupo > 5) {
            printf("Grupo invalido.\n");
            continue;
        }

        consultarHorarios(grupo - 1);

        printf("Ingrese la hora inicial del horario que desea agregar (HH:MM): ");
        scanf("%s", horaInicial);
        printf("Ingrese la hora final del horario que desea agregar (HH:MM): ");
        scanf("%s", horaFinal);

        if (horarioAlumnoExiste(horaInicial, horaFinal)) {
            printf("Error: Ya existe un horario en ese intervalo de tiempo en su horario.\n");
            continue;
        }

        nuevoHorario = (Horario *)malloc(sizeof(Horario));
        Horario *temp = grupos[grupo - 1];

        while (temp != NULL) {
            if (strcmp(temp->horaInicial, horaInicial) == 0 && strcmp(temp->horaFinal, horaFinal) == 0) {
                strcpy(nuevoHorario->nombreClase, temp->nombreClase);
                strcpy(nuevoHorario->horaInicial, temp->horaInicial);
                strcpy(nuevoHorario->horaFinal, temp->horaFinal);
                strcpy(nuevoHorario->grupo, temp->grupo);
                strcpy(nuevoHorario->profesor, temp->profesor);
                nuevoHorario->siguiente = NULL;

                if (horarioAlumno == NULL) {
                    horarioAlumno = nuevoHorario;
                } else {
                    Horario *ultimo = horarioAlumno;
                    while (ultimo->siguiente != NULL) {
                        ultimo = ultimo->siguiente;
                    }
                    ultimo->siguiente = nuevoHorario;
                }

                printf("Horario agregado con exito.\n");
                break;
            }
            temp = temp->siguiente;
        }

        if (temp == NULL) {
            printf("Horario no encontrado en el grupo seleccionado.\n");
            free(nuevoHorario);
        }

        if (!horarioAlumnoCompleto()) {
            printf("Desea agregar otro horario? (s/n): ");
            scanf(" %c", &continuar);
        } else {
            printf("Su horario está completo.\n");
            break;
        }
    }

    mostrarHorarioAlumno();
}

void eliminarHorarioAlumno() {
    char horaInicial[10], horaFinal[10];
    Horario *temp = horarioAlumno;
    Horario *prev = NULL;
    int encontrado = 0;

    printf("Ingrese la hora inicial del horario que desea eliminar (HH:MM): ");
    scanf("%s", horaInicial);
    printf("Ingrese la hora final del horario que desea eliminar (HH:MM): ");
    scanf("%s", horaFinal);

    while (temp != NULL) {
        if (strcmp(temp->horaInicial, horaInicial) == 0 && strcmp(temp->horaFinal, horaFinal) == 0) {
            encontrado = 1;
            if (prev == NULL) {
                horarioAlumno = temp->siguiente;
            } else {
                prev->siguiente = temp->siguiente;
            }
            free(temp);
            printf("Horario eliminado con exito.\n");
            break;
        }
        prev = temp;
        temp = temp->siguiente;
    }

    if (!encontrado) {
        printf("Horario no encontrado en su horario.\n");
    }

    mostrarHorarioAlumno();
}

void mostrarHorarioAlumno() {
    Horario *temp = horarioAlumno;

    printf("Su horario de clases:\n");
    while (temp != NULL) {
        printf("Nombre de la clase: %s\n", temp->nombreClase);
        printf("Hora inicial: %s\n", temp->horaInicial);
        printf("Hora final: %s\n", temp->horaFinal);
        printf("Grupo: %s\n", temp->grupo);
        printf("Profesor: %s\n\n", temp->profesor);
        temp = temp->siguiente;
    }
}

void salir() {
    printf("Saliendo...\n");
    login();
}
