#ifndef HORARIO_H
#define HORARIO_H

typedef struct Horario {
    char nombreClase[50];
    char horaInicial[10];
    char horaFinal[10];
    char grupo[10];
    char profesor[50];
    struct Horario *siguiente;
} Horario;

typedef struct Usuario {
    char username[50];
    char password[50];
    char nombreCompleto[100];
    char tipoUsuario[20];
} Usuario;

extern Horario *grupos[5];
extern Usuario usuarios[5];
extern Horario *horarioAlumno;

void mostrarMenu(char *tipoUsuario);
void login();
void agregarHorario(int grupo);
void modificarHorario(int grupo);
void eliminarHorario(int grupo);
void consultarHorarios(int grupo);
void armarHorarioAlumno();
void eliminarHorarioAlumno();
void mostrarHorarioAlumno();
void salir();
int horarioAlumnoCompleto();
int horarioExiste(int grupo, char *horaInicial, char *horaFinal);
int horarioAlumnoExiste(char *horaInicial, char *horaFinal);

#endif
