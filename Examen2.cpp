#include <iostream>
#include <string>

using namespace std;

const int MAX_PACIENTES = 50;
const int MAX_MEDICOS = 10;
const int MAX_DIAS = 5;      // 5 dias
const int MAX_HORAS = 5;     // 5 horarios por dia
const int MAX_ENFERMEDADES = 50;


// Tenemos los arreglos para los pacientees 
int expediente[MAX_PACIENTES];
string nombrePaciente[MAX_PACIENTES];
int edadPaciente[MAX_PACIENTES];
string telefonoPaciente[MAX_PACIENTES];
string historialPaciente[MAX_PACIENTES];
int totalPacientes = 0;
int siguienteExpediente = 1000;


// Estos arreglos son para los medicos
int codigoMedico[MAX_MEDICOS];
string nombreMedico[MAX_MEDICOS];
string especialidadMedico[MAX_MEDICOS];
int totalMedicos = 0;
int siguienteCodigoMedico = 1;

// Aca tenemos la matriz para poder sacar las citas
int citaPaciente[MAX_MEDICOS][MAX_DIAS * MAX_HORAS];
int citaEstado[MAX_MEDICOS][MAX_DIAS * MAX_HORAS];


string citaMotivo[MAX_MEDICOS][MAX_DIAS * MAX_HORAS];
string citaDiagnostico[MAX_MEDICOS][MAX_DIAS * MAX_HORAS];
int citaSatisfaccion[MAX_MEDICOS][MAX_DIAS * MAX_HORAS];

//Tenemos los arreglos para las enfermedades
string enfermedadNombre[MAX_ENFERMEDADES];
int enfermedadCantidad[MAX_ENFERMEDADES];
int totalEnfermedades = 0;

//Aca tenemos la matriz para seleccionar dia y hora de la cita
int obtenerColumna(int dia, int hora) {
    return (dia * MAX_HORAS) + hora;
}

string nombreDia(int dia) {
    if (dia == 0) return "Lunes";
    if (dia == 1) return "Martes";
    if (dia == 2) return "Miercoles";
    if (dia == 3) return "Jueves";
    if (dia == 4) return "Viernes";
    return "Desconocido";
}

string nombreHora(int hora) {
    if (hora == 0) return "8:00";
    if (hora == 1) return "9:00";
    if (hora == 2) return "10:00";
    if (hora == 3) return "11:00";
    if (hora == 4) return "12:00";
    return "Hora no valida";
}

int buscarPacientePorExpediente(int numExp) {
    for (int i = 0; i < totalPacientes; i++) {
        if (expediente[i] == numExp) {
            return i;
        }
    }
    return -1;
}

int buscarMedicoPorCodigo(int codigo) {
    for (int i = 0; i < totalMedicos; i++) {
        if (codigoMedico[i] == codigo) {
            return i;
        }
    }
    return -1;
}

void inicializarMatrices() {
    for (int i = 0; i < MAX_MEDICOS; i++) {
        for (int j = 0; j < MAX_DIAS * MAX_HORAS; j++) {
            citaPaciente[i][j] = -1;
            citaEstado[i][j] = 0;
            citaMotivo[i][j] = "";
            citaDiagnostico[i][j] = "";
            citaSatisfaccion[i][j] = 0;
        }
    }
}

void registrarEnfermedad(string nombre) {
    bool encontrada = false;

    for (int i = 0; i < totalEnfermedades; i++) {
        if (enfermedadNombre[i] == nombre) {
            enfermedadCantidad[i]++;
            encontrada = true;
            break;
        }
    }

    if (!encontrada && totalEnfermedades < MAX_ENFERMEDADES) {
        enfermedadNombre[totalEnfermedades] = nombre;
        enfermedadCantidad[totalEnfermedades] = 1;
        totalEnfermedades++;
    }
}

// En este modulo registramos al paciente
void registrarPaciente() {
    if (totalPacientes >= MAX_PACIENTES) {
        cout << "\nNo se pueden registrar mas pacientes.\n";
        return;
    }

    cout << "\n--- REGISTRO DE PACIENTE ---\n";
    cout << "Nombre del paciente: ";
    cin.ignore();
    getline(cin, nombrePaciente[totalPacientes]);

    cout << "Edad: ";
    cin >> edadPaciente[totalPacientes];

    cout << "Telefono: ";
    cin.ignore();
    getline(cin, telefonoPaciente[totalPacientes]);

    expediente[totalPacientes] = siguienteExpediente;
    historialPaciente[totalPacientes] = "Paciente nuevo. Sin historial aun.";

    cout << "\nPaciente registrado correctamente.\n";
    cout << "Numero de expediente asignado: " << expediente[totalPacientes] << endl;

    totalPacientes++;
    siguienteExpediente++;
}


//Modulo para mostrar los pacientes que se registraron
void mostrarPacientes() {
    cout << "\n--- LISTA DE PACIENTES ---\n";

    if (totalPacientes == 0) {
        cout << "No hay pacientes registrados.\n";
        return;
    }

    for (int i = 0; i < totalPacientes; i++) {
        cout << "\nPaciente #" << i + 1 << endl;
        cout << "Expediente: " << expediente[i] << endl;
        cout << "Nombre: " << nombrePaciente[i] << endl;
        cout << "Edad: " << edadPaciente[i] << endl;
        cout << "Telefono: " << telefonoPaciente[i] << endl;
    }
}

//Modulo para hacer las busqueda del paciente
void buscarPaciente() {
    int numExp;
    cout << "\n--- BUSCAR PACIENTE ---\n";
    cout << "Ingrese numero de expediente: ";
    cin >> numExp;

    int pos = buscarPacientePorExpediente(numExp);

    if (pos == -1) {
        cout << "Paciente no encontrado.\n";
    } else {
        cout << "\nPaciente encontrado:\n";
        cout << "Expediente: " << expediente[pos] << endl;
        cout << "Nombre: " << nombrePaciente[pos] << endl;
        cout << "Edad: " << edadPaciente[pos] << endl;
        cout << "Telefono: " << telefonoPaciente[pos] << endl;
        cout << "Historial: " << historialPaciente[pos] << endl;
    }
}

// Aca vamos a registrar los medicos con su especialidad
void registrarMedico() {
    if (totalMedicos >= MAX_MEDICOS) {
        cout << "\nNo se pueden registrar mas medicos.\n";
        return;
    }

    cout << "\n--- REGISTRO DE MEDICO ---\n";

    codigoMedico[totalMedicos] = siguienteCodigoMedico;

    cout << "Nombre del medico: ";
    cin.ignore();
    getline(cin, nombreMedico[totalMedicos]);

    cout << "Especialidad: ";
    getline(cin, especialidadMedico[totalMedicos]);

    cout << "\nMedico registrado correctamente.\n";
    cout << "Codigo del medico: " << codigoMedico[totalMedicos] << endl;

    totalMedicos++;
    siguienteCodigoMedico++;
}

//Modulo para buscar los medicos ingresados
void mostrarMedicos() {
    cout << "\n--- LISTA DE MEDICOS ---\n";

    if (totalMedicos == 0) {
        cout << "No hay medicos registrados.\n";
        return;
    }

    for (int i = 0; i < totalMedicos; i++) {
        cout << "\nMedico #" << i + 1 << endl;
        cout << "Codigo: " << codigoMedico[i] << endl;
        cout << "Nombre: " << nombreMedico[i] << endl;
        cout << "Especialidad: " << especialidadMedico[i] << endl;
    }
}


//Modulo para realizar el proceso de sacar la cita
void programarCita() {
    if (totalPacientes == 0 || totalMedicos == 0) {
        cout << "\nPrimero debe registrar pacientes y medicos.\n";
        return;
    }

    int numExp, codMed, dia, hora;
    string motivo;

    cout << "\n--- PROGRAMAR CITA ---\n";

    cout << "Ingrese numero de expediente del paciente: ";
    cin >> numExp;
    int posPaciente = buscarPacientePorExpediente(numExp);

    if (posPaciente == -1) {
        cout << "Paciente no encontrado.\n";
        return;
    }

    mostrarMedicos();
    cout << "\nIngrese codigo del medico: ";
    cin >> codMed;
    int posMedico = buscarMedicoPorCodigo(codMed);

    if (posMedico == -1) {
        cout << "Medico no encontrado.\n";
        return;
    }

    cout << "\nDias disponibles:\n";
    cout << "0. Lunes\n1. Martes\n2. Miercoles\n3. Jueves\n4. Viernes\n";
    cout << "Ingrese el dia: ";
    cin >> dia;

    cout << "\nHorarios disponibles:\n";
    cout << "0. 8:00\n1. 9:00\n2. 10:00\n3. 11:00\n4. 12:00\n";
    cout << "Ingrese la hora: ";
    cin >> hora;

    if (dia < 0 || dia >= MAX_DIAS || hora < 0 || hora >= MAX_HORAS) {
        cout << "Dia u hora no validos.\n";
        return;
    }

    int col = obtenerColumna(dia, hora);

    if (citaEstado[posMedico][col] != 0) {
        cout << "Ese espacio ya esta ocupado.\n";
        return;
    }

    cout << "Motivo de la consulta: ";
    cin.ignore();
    getline(cin, motivo);

    citaPaciente[posMedico][col] = posPaciente;
    citaEstado[posMedico][col] = 1;
    citaMotivo[posMedico][col] = motivo;

    cout << "\nCita programada correctamente.\n";
    cout << "Paciente: " << nombrePaciente[posPaciente] << endl;
    cout << "Medico: " << nombreMedico[posMedico] << endl;
    cout << "Especialidad: " << especialidadMedico[posMedico] << endl;
    cout << "Dia: " << nombreDia(dia) << endl;
    cout << "Hora: " << nombreHora(hora) << endl;
}

//Modulo para mostrar las citas programadas
void mostrarCitas() {
    cout << "\n--- LISTA DE CITAS ---\n";

    bool hayCitas = false;

    for (int i = 0; i < totalMedicos; i++) {
        cout << "\nMedico: " << nombreMedico[i] << " - " << especialidadMedico[i] << endl;

        for (int dia = 0; dia < MAX_DIAS; dia++) {
            for (int hora = 0; hora < MAX_HORAS; hora++) {
                int col = obtenerColumna(dia, hora);

                if (citaEstado[i][col] != 0) {
                    hayCitas = true;

                    cout << "Dia: " << nombreDia(dia)
                         << " | Hora: " << nombreHora(hora)
                         << " | Paciente: " << nombrePaciente[citaPaciente[i][col]]
                         << " | Estado: ";

                    if (citaEstado[i][col] == 1) cout << "Programada";
                    if (citaEstado[i][col] == 2) cout << "Atendida";
                    if (citaEstado[i][col] == 3) cout << "Ausente";

                    cout << endl;
                }
            }
        }
    }

    if (!hayCitas) {
        cout << "No hay citas registradas.\n";
    }
}

//En este modulo vamos atender la cita, sea ausente o atendida por le medico
void atenderCita() {
    int codMed, dia, hora;

    cout << "\n--- ATENDER CITA ---\n";

    if (totalMedicos == 0) {
        cout << "No hay medicos registrados.\n";
        return;
    }

    mostrarMedicos();

    cout << "\nIngrese codigo del medico: ";
    cin >> codMed;
    int posMedico = buscarMedicoPorCodigo(codMed);

    if (posMedico == -1) {
        cout << "Medico no encontrado.\n";
        return;
    }

    cout << "Ingrese dia (0=Lunes, 1=Martes, 2=Miercoles, 3=Jueves, 4=Viernes): ";
    cin >> dia;
    cout << "Ingrese hora (0=8:00, 1=9:00, 2=10:00, 3=11:00, 4=12:00): ";
    cin >> hora;

    if (dia < 0 || dia >= MAX_DIAS || hora < 0 || hora >= MAX_HORAS) {
        cout << "Dia u hora no validos.\n";
        return;
    }

    int col = obtenerColumna(dia, hora);

    if (citaEstado[posMedico][col] != 1) {
        cout << "No hay una cita programada en ese espacio.\n";
        return;
    }

    int posPaciente = citaPaciente[posMedico][col];
    int opcion;
    string diagnostico;
    int satisfaccion;

    cout << "\nPaciente: " << nombrePaciente[posPaciente] << endl;
    cout << "Motivo: " << citaMotivo[posMedico][col] << endl;

    cout << "\n1. Marcar como atendida\n";
    cout << "2. Marcar como ausente\n";
    cout << "Seleccione una opcion: ";
    cin >> opcion;

    if (opcion == 1) {
        cout << "Digite el diagnostico: ";
        cin.ignore();
        getline(cin, diagnostico);

        cout << "Calificacion de satisfaccion del paciente (1 a 5): ";
        cin >> satisfaccion;

        if (satisfaccion < 1 || satisfaccion > 5) {
            satisfaccion = 3;
        }

        citaEstado[posMedico][col] = 2;
        citaDiagnostico[posMedico][col] = diagnostico;
        citaSatisfaccion[posMedico][col] = satisfaccion;

        historialPaciente[posPaciente] += "\nConsulta con Dr(a). " + nombreMedico[posMedico] +
                                          " | Especialidad: " + especialidadMedico[posMedico] +
                                          " | Dia: " + nombreDia(dia) +
                                          " | Hora: " + nombreHora(hora) +
                                          " | Motivo: " + citaMotivo[posMedico][col] +
                                          " | Diagnostico: " + diagnostico;

        registrarEnfermedad(diagnostico);

        cout << "\nConsulta registrada correctamente.\n";
    }
    else if (opcion == 2) {
        citaEstado[posMedico][col] = 3;
        cout << "La cita fue marcada como ausente.\n";
    }
    else {
        cout << "Opcion no valida.\n";
    }
}

//Historial del paciente que ya fue atendido en la clinica
void verHistorialPaciente() {
    int numExp;
    cout << "\n--- VER HISTORIAL MEDICO ---\n";
    cout << "Ingrese numero de expediente: ";
    cin >> numExp;

    int pos = buscarPacientePorExpediente(numExp);

    if (pos == -1) {
        cout << "Paciente no encontrado.\n";
        return;
    }

    cout << "\nPaciente: " << nombrePaciente[pos] << endl;
    cout << "Expediente: " << expediente[pos] << endl;
    cout << "Historial medico:\n" << historialPaciente[pos] << endl;
}

//Los reportes de los pacientes atendidos diariamente
void reportePorDia() {
    cout << "\n--- REPORTE DE PACIENTES ATENDIDOS POR DIA ---\n";

    for (int dia = 0; dia < MAX_DIAS; dia++) {
        int contador = 0;

        for (int med = 0; med < totalMedicos; med++) {
            for (int hora = 0; hora < MAX_HORAS; hora++) {
                int col = obtenerColumna(dia, hora);
                if (citaEstado[med][col] == 2) {
                    contador++;
                }
            }
        }

        cout << nombreDia(dia) << ": " << contador << " pacientes atendidos.\n";
    }
}

//Este reporte genera el historial de los medicos, los pacientes que atienden
void reportePorMedico() {
    cout << "\n--- REPORTE DE PACIENTES ATENDIDOS POR MEDICO ---\n";

    for (int med = 0; med < totalMedicos; med++) {
        int contador = 0;

        for (int col = 0; col < MAX_DIAS * MAX_HORAS; col++) {
            if (citaEstado[med][col] == 2) {
                contador++;
            }
        }

        cout << nombreMedico[med] << " (" << especialidadMedico[med] << "): "
             << contador << " pacientes atendidos.\n";
    }
}

//Aca se genera el historial de los medicos que mas atienden pacientes
void medicoConMasPacientes() {
    cout << "\n--- MEDICO CON MAS PACIENTES ATENDIDOS ---\n";

    if (totalMedicos == 0) {
        cout << "No hay medicos registrados.\n";
        return;
    }

    int mayor = -1;
    int posMayor = -1;

    for (int med = 0; med < totalMedicos; med++) {
        int contador = 0;

        for (int col = 0; col < MAX_DIAS * MAX_HORAS; col++) {
            if (citaEstado[med][col] == 2) {
                contador++;
            }
        }

        if (contador > mayor) {
            mayor = contador;
            posMayor = med;
        }
    }

    if (posMayor != -1) {
        cout << "Medico con mas pacientes: " << nombreMedico[posMayor] << endl;
        cout << "Especialidad: " << especialidadMedico[posMayor] << endl;
        cout << "Cantidad atendida: " << mayor << endl;
    }
}

//Historial de las enfermedades mas comunes en la clinica
void enfermedadesMasComunes() {
    cout << "\n--- ENFERMEDADES MAS COMUNES ---\n";

    if (totalEnfermedades == 0) {
        cout << "No hay diagnosticos registrados aun.\n";
        return;
    }

    for (int i = 0; i < totalEnfermedades; i++) {
        cout << enfermedadNombre[i] << ": " << enfermedadCantidad[i] << endl;
    }
}

//Reporte de las especialidades que mas se solicitan en atencion
void especialidadesMasSolicitadas() {
    cout << "\n--- ESPECIALIDADES MAS SOLICITADAS ---\n";

    if (totalMedicos == 0) {
        cout << "No hay medicos registrados.\n";
        return;
    }

    for (int med = 0; med < totalMedicos; med++) {
        int contador = 0;

        for (int col = 0; col < MAX_DIAS * MAX_HORAS; col++) {
            if (citaEstado[med][col] == 1 || citaEstado[med][col] == 2 || citaEstado[med][col] == 3) {
                contador++;
            }
        }

        cout << especialidadMedico[med] << " - Dr(a). " << nombreMedico[med]
             << ": " << contador << " citas registradas.\n";
    }
}

//Aca valoramos la satisfacccion de los pacientes
void eficienciaYSatisfaccion() {
    cout << "\n--- REPORTE DE EFICIENCIA Y SATISFACCION ---\n";

    int totalProgramadas = 0;
    int totalAtendidas = 0;
    int sumaSatisfaccion = 0;
    int cantidadCalificaciones = 0;

    for (int med = 0; med < totalMedicos; med++) {
        for (int col = 0; col < MAX_DIAS * MAX_HORAS; col++) {
            if (citaEstado[med][col] == 1 || citaEstado[med][col] == 2 || citaEstado[med][col] == 3) {
                totalProgramadas++;
            }

            if (citaEstado[med][col] == 2) {
                totalAtendidas++;
                sumaSatisfaccion += citaSatisfaccion[med][col];
                cantidadCalificaciones++;
            }
        }
    }

    double eficiencia = 0;
    double promedioSatisfaccion = 0;

    if (totalProgramadas > 0) {
        eficiencia = (double)totalAtendidas * 100 / totalProgramadas;
    }

    if (cantidadCalificaciones > 0) {
        promedioSatisfaccion = (double)sumaSatisfaccion / cantidadCalificaciones;
    }

    cout << "Total de citas programadas: " << totalProgramadas << endl;
    cout << "Total de citas atendidas: " << totalAtendidas << endl;
    cout << "Eficiencia de la clinica: " << eficiencia << "%" << endl;
    cout << "Promedio de satisfaccion: " << promedioSatisfaccion << " / 5" << endl;
}

//Menu de los reportes que queremos consultar
void menuReportes() {
    int op;

    do {
        cout << "\n===== MENU DE REPORTES =====\n";
        cout << "1. Pacientes atendidos por dia\n";
        cout << "2. Pacientes atendidos por medico\n";
        cout << "3. Medico con mas pacientes\n";
        cout << "4. Enfermedades mas comunes\n";
        cout << "5. Especialidades mas solicitadas\n";
        cout << "6. Eficiencia y satisfaccion\n";
        cout << "0. Volver al menu principal\n";
        cout << "Seleccione una opcion: ";
        cin >> op;

        switch (op) {
            case 1: reportePorDia(); break;
            case 2: reportePorMedico(); break;
            case 3: medicoConMasPacientes(); break;
            case 4: enfermedadesMasComunes(); break;
            case 5: especialidadesMasSolicitadas(); break;
            case 6: eficienciaYSatisfaccion(); break;
            case 0: cout << "Regresando...\n"; break;
            default: cout << "Opcion invalida.\n";
        }

    } while (op != 0);
}

//Este es el menu principal del programa, aca lo iniciamos
int main() {
    inicializarMatrices();

    int opcion;

    do {
        cout << "\n=========== CLINICA UTC ===========\n";
        cout << "1. Registrar paciente\n";
        cout << "2. Mostrar pacientes\n";
        cout << "3. Buscar paciente por expediente\n";
        cout << "4. Registrar medico\n";
        cout << "5. Mostrar medicos\n";
        cout << "6. Programar cita\n";
        cout << "7. Mostrar citas\n";
        cout << "8. Atender cita\n";
        cout << "9. Ver historial medico de paciente\n";
        cout << "10. Reportes\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: registrarPaciente(); break;
            case 2: mostrarPacientes(); break;
            case 3: buscarPaciente(); break;
            case 4: registrarMedico(); break;
            case 5: mostrarMedicos(); break;
            case 6: programarCita(); break;
            case 7: mostrarCitas(); break;
            case 8: atenderCita(); break;
            case 9: verHistorialPaciente(); break;
            case 10: menuReportes(); break;
            case 0: cout << "\nSaliendo del sistema...\n"; break;
            default: cout << "\nOpcion invalida.\n";
        }

    } while (opcion != 0);

    return 0;
}
