#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

enum class Deporte {
    Futbol,
    Baloncesto,
    Voleibol,
    Ecuavoley
};

struct ReglasDeporte {
    Deporte deporte;
    std::string nombreDeporte;
    std::string modalidad;
    std::string unidadMarcador;
    int minimo;
    int maximo;
    int valorGanadorObligatorio;
    bool permiteEmpateEnMarcador;
};

struct Equipo {
    int id;
    std::string nombre;
    Deporte deporte;
    std::string modalidad;
    int favor;
    int contra;
    int victorias;
    int derrotas;
    bool enCompetencia;
    bool campeon;
};

struct Partido {
    int ronda;
    int numero;
    int equipoA;
    int equipoB;
    int marcadorA;
    int marcadorB;
    int ganador;
    bool jugado;
    bool bye;
};

struct Torneo {
    ReglasDeporte reglas;
    std::vector<Equipo> equipos;
    std::vector<std::vector<Partido> > rondas;
    int tamanoLlave;
    int byes;
    int rondaActual;
    bool creado;
    bool finalizado;
    int campeon;
};

std::string estadoEquipo(const Equipo& equipo) {
    if (equipo.campeon) {
        return "CAMPEON";
    }
    if (equipo.enCompetencia) {
        return "EN_LLAVE";
    }
    return "ELIMINADO";
}

std::string leerLineaNoVacia(const std::string& mensaje) {
    std::string texto;
    while (texto.empty()) {
        std::cout << mensaje;
        std::getline(std::cin, texto);
        if (texto.empty()) {
            std::cout << "Entrada vacia. Intente nuevamente.\n";
        }
    }
    return texto;
}

int leerEntero(const std::string& mensaje, int minimo, int maximo) {
    int valor = minimo;
    bool valido = false;
    while (!valido) {
        std::cout << mensaje;
        std::string linea;
        std::getline(std::cin, linea);
        std::stringstream ss(linea);
        char extra = '\0';
        if ((ss >> valor) && !(ss >> extra) && valor >= minimo && valor <= maximo) {
            valido = true;
        } else {
            std::cout << "Ingrese un numero entero entre " << minimo << " y " << maximo << ".\n";
        }
    }
    return valor;
}

int siguientePotenciaDeDos(int n) {
    int potencia = 1;
    while (potencia < n) {
        potencia *= 2;
    }
    return potencia;
}

std::string nombreEquipo(const Torneo& torneo, int id) {
    if (id >= 0 && id < static_cast<int>(torneo.equipos.size())) {
        return torneo.equipos[id].nombre;
    }
    return "SIN_EQUIPO";
}

std::string nombreRonda(int indiceRonda, int totalRondas) {
    int faltan = totalRondas - indiceRonda;
    if (faltan == 1) {
        return "Final";
    }
    if (faltan == 2) {
        return "Semifinal";
    }
    if (faltan == 3) {
        return "Cuartos de final";
    }
    return "Ronda " + std::to_string(indiceRonda + 1);
}

int totalRondasPorLlave(int tamanoLlave) {
    int rondas = 0;
    int valor = tamanoLlave;
    while (valor > 1) {
        valor /= 2;
        rondas++;
    }
    return rondas;
}

ReglasDeporte seleccionarReglas() {
    std::cout << "\n=== Seleccion de deporte y modalidad ===\n";
    std::cout << "1. Futbol 11 vs 11\n";
    std::cout << "2. Futbol 9 vs 9\n";
    std::cout << "3. Futbol 7 vs 7\n";
    std::cout << "4. Futbol 5 vs 5\n";
    std::cout << "5. Baloncesto 5 vs 5 FIBA\n";
    std::cout << "6. Baloncesto 3x3\n";
    std::cout << "7. Voleibol Sala 6 vs 6\n";
    std::cout << "8. Ecuavoley Tradicional 3 vs 3 a quinces\n";

    int opcion = leerEntero("Opcion: ", 1, 8);
    if (opcion == 1) {
        return {Deporte::Futbol, "Futbol", "11 vs 11", "goles", 0, std::numeric_limits<int>::max(), 0, false};
    }
    if (opcion == 2) {
        return {Deporte::Futbol, "Futbol", "9 vs 9", "goles", 0, std::numeric_limits<int>::max(), 0, false};
    }
    if (opcion == 3) {
        return {Deporte::Futbol, "Futbol", "7 vs 7", "goles", 0, std::numeric_limits<int>::max(), 0, false};
    }
    if (opcion == 4) {
        return {Deporte::Futbol, "Futbol", "5 vs 5", "goles", 0, std::numeric_limits<int>::max(), 0, false};
    }
    if (opcion == 5) {
        return {Deporte::Baloncesto, "Baloncesto", "5 vs 5 FIBA", "puntos", 0, std::numeric_limits<int>::max(), 0, false};
    }
    if (opcion == 6) {
        return {Deporte::Baloncesto, "Baloncesto", "3x3", "puntos", 0, std::numeric_limits<int>::max(), 0, false};
    }
    if (opcion == 7) {
        return {Deporte::Voleibol, "Voleibol", "Sala 6 vs 6", "sets", 0, 3, 3, false};
    }
    return {Deporte::Ecuavoley, "Ecuavoley", "Tradicional 3 vs 3", "quinces", 0, 2, 2, false};
}

void guardarTorneoOficial(const Torneo& torneo, const std::string& ruta) {
    std::ofstream archivo(ruta.c_str());
    if (!archivo) {
        std::cout << "No se pudo abrir " << ruta << " para guardar.\n";
        return;
    }

    archivo << "MEGA GESTOR DE TORNEOS MULTIDEPORTE\n";
    archivo << "====================================\n\n";

    if (!torneo.creado) {
        archivo << "No existe torneo creado.\n";
        return;
    }

    archivo << "Deporte: " << torneo.reglas.nombreDeporte << "\n";
    archivo << "Modalidad: " << torneo.reglas.modalidad << "\n";
    archivo << "Unidad de marcador: " << torneo.reglas.unidadMarcador << "\n";
    archivo << "Equipos ingresados: " << torneo.equipos.size() << "\n";
    archivo << "Tamano oficial de llave: " << torneo.tamanoLlave << "\n";
    archivo << "Byes calculados: " << torneo.byes << "\n";
    archivo << "Estado: " << (torneo.finalizado ? "FINALIZADO" : "EN_PROGRESO") << "\n";
    if (torneo.finalizado && torneo.campeon >= 0) {
        archivo << "Campeon: " << nombreEquipo(torneo, torneo.campeon) << "\n";
    }

    archivo << "\nEQUIPOS\n";
    archivo << "-------\n";
    archivo << std::left << std::setw(5) << "ID"
            << std::setw(28) << "Nombre"
            << std::setw(14) << "Favor"
            << std::setw(14) << "Contra"
            << std::setw(12) << "Victorias"
            << std::setw(12) << "Derrotas"
            << "Estado\n";

    for (const Equipo& equipo : torneo.equipos) {
        archivo << std::left << std::setw(5) << equipo.id
                << std::setw(28) << equipo.nombre
                << std::setw(14) << equipo.favor
                << std::setw(14) << equipo.contra
                << std::setw(12) << equipo.victorias
                << std::setw(12) << equipo.derrotas
                << estadoEquipo(equipo) << "\n";
    }

    int totalRondas = totalRondasPorLlave(torneo.tamanoLlave);
    archivo << "\nLLAVES\n";
    archivo << "------\n";
    for (int r = 0; r < static_cast<int>(torneo.rondas.size()); r++) {
        archivo << "\n" << nombreRonda(r, totalRondas) << "\n";
        for (const Partido& partido : torneo.rondas[r]) {
            archivo << "Partido " << partido.numero << ": "
                    << nombreEquipo(torneo, partido.equipoA) << " vs ";

            if (partido.bye) {
                archivo << "BYE";
            } else {
                archivo << nombreEquipo(torneo, partido.equipoB);
            }

            if (partido.jugado && partido.bye) {
                archivo << " | Avanza: " << nombreEquipo(torneo, partido.ganador);
            } else if (partido.jugado) {
                archivo << " | Resultado: " << partido.marcadorA << "-"
                        << partido.marcadorB << " " << torneo.reglas.unidadMarcador
                        << " | Ganador: " << nombreEquipo(torneo, partido.ganador);
            } else {
                archivo << " | Pendiente";
            }
            archivo << "\n";
        }
    }
}

void imprimirResumen(const Torneo& torneo) {
    if (!torneo.creado) {
        std::cout << "\nNo hay torneo creado.\n";
        return;
    }

    std::cout << "\n=== Estado del torneo ===\n";
    std::cout << "Deporte: " << torneo.reglas.nombreDeporte << " - " << torneo.reglas.modalidad << "\n";
    std::cout << "Equipos: " << torneo.equipos.size()
              << " | Llave: " << torneo.tamanoLlave
              << " | Byes: " << torneo.byes << "\n";
    if (torneo.finalizado && torneo.campeon >= 0) {
        std::cout << "Campeon: " << nombreEquipo(torneo, torneo.campeon) << "\n";
    }

    std::cout << "\nEquipos\n";
    for (const Equipo& equipo : torneo.equipos) {
        std::cout << equipo.id << ". " << equipo.nombre
                  << " | Favor: " << equipo.favor
                  << " | Contra: " << equipo.contra
                  << " | V: " << equipo.victorias
                  << " | D: " << equipo.derrotas
                  << " | " << estadoEquipo(equipo) << "\n";
    }

    int totalRondas = totalRondasPorLlave(torneo.tamanoLlave);
    std::cout << "\nLlaves\n";
    for (int r = 0; r < static_cast<int>(torneo.rondas.size()); r++) {
        std::cout << "\n" << nombreRonda(r, totalRondas) << "\n";
        for (const Partido& partido : torneo.rondas[r]) {
            std::cout << "  Partido " << partido.numero << ": "
                      << nombreEquipo(torneo, partido.equipoA) << " vs ";

            if (partido.bye) {
                std::cout << "BYE";
            } else {
                std::cout << nombreEquipo(torneo, partido.equipoB);
            }

            if (partido.jugado && partido.bye) {
                std::cout << " | Avanza " << nombreEquipo(torneo, partido.ganador);
            } else if (partido.jugado) {
                std::cout << " | " << partido.marcadorA << "-"
                          << partido.marcadorB << " " << torneo.reglas.unidadMarcador
                          << " | Gana " << nombreEquipo(torneo, partido.ganador);
            } else {
                std::cout << " | Pendiente";
            }
            std::cout << "\n";
        }
    }
}

void actualizarCampeonSiCorresponde(Torneo& torneo, const std::vector<int>& ganadores) {
    if (ganadores.size() == 1U) {
        torneo.finalizado = true;
        torneo.campeon = ganadores[0];
        for (Equipo& equipo : torneo.equipos) {
            equipo.campeon = (equipo.id == torneo.campeon);
            equipo.enCompetencia = equipo.campeon;
        }
    }
}

bool rondaCompletada(const std::vector<Partido>& ronda) {
    for (const Partido& partido : ronda) {
        if (!partido.jugado) {
            return false;
        }
    }
    return true;
}

std::vector<int> ganadoresDeRonda(const std::vector<Partido>& ronda) {
    std::vector<int> ganadores;
    for (const Partido& partido : ronda) {
        if (partido.jugado && partido.ganador >= 0) {
            ganadores.push_back(partido.ganador);
        }
    }
    return ganadores;
}

void prepararSiguienteRonda(Torneo& torneo) {
    if (torneo.finalizado || torneo.rondas.empty()) {
        return;
    }

    int indice = static_cast<int>(torneo.rondas.size()) - 1;
    if (!rondaCompletada(torneo.rondas[indice])) {
        return;
    }

    std::vector<int> ganadores = ganadoresDeRonda(torneo.rondas[indice]);
    actualizarCampeonSiCorresponde(torneo, ganadores);
    if (torneo.finalizado) {
        return;
    }

    std::vector<Partido> nuevaRonda;
    int numero = 1;
    for (int i = 0; i + 1 < static_cast<int>(ganadores.size()); i += 2) {
        Partido partido;
        partido.ronda = indice + 2;
        partido.numero = numero;
        partido.equipoA = ganadores[i];
        partido.equipoB = ganadores[i + 1];
        partido.marcadorA = 0;
        partido.marcadorB = 0;
        partido.ganador = -1;
        partido.jugado = false;
        partido.bye = false;
        nuevaRonda.push_back(partido);
        numero++;
    }

    torneo.rondas.push_back(nuevaRonda);
    torneo.rondaActual = static_cast<int>(torneo.rondas.size()) - 1;
}

void generarLlaveInicial(Torneo& torneo) {
    int cantidad = static_cast<int>(torneo.equipos.size());
    torneo.tamanoLlave = siguientePotenciaDeDos(cantidad);
    torneo.byes = torneo.tamanoLlave - cantidad;
    torneo.rondas.clear();
    torneo.rondaActual = 0;
    torneo.finalizado = false;
    torneo.campeon = -1;

    if (cantidad == 1) {
        torneo.finalizado = true;
        torneo.campeon = 0;
        torneo.equipos[0].campeon = true;
        torneo.equipos[0].enCompetencia = true;
        return;
    }

    std::vector<Partido> primeraRonda;
    int numero = 1;

    /*
        Algoritmo de emparejamiento:
        1. Se calcula la potencia de 2 inmediata superior o igual a N.
        2. La diferencia entre esa potencia y N indica cuantos byes hacen falta.
        3. Los primeros sembrados reciben esos byes y quedan como ganadores
           automaticos de la primera ronda.
        4. Los equipos restantes se emparejan de dos en dos. Despues de esta
           ronda, byes + ganadores jugados siempre forma una potencia de 2 / 2,
           por lo que las siguientes rondas avanzan en pares exactos hasta la final.
    */
    for (int i = 0; i < torneo.byes; i++) {
        Partido partido;
        partido.ronda = 1;
        partido.numero = numero;
        partido.equipoA = i;
        partido.equipoB = -1;
        partido.marcadorA = 0;
        partido.marcadorB = 0;
        partido.ganador = i;
        partido.jugado = true;
        partido.bye = true;
        primeraRonda.push_back(partido);
        numero++;
    }

    for (int i = torneo.byes; i + 1 < cantidad; i += 2) {
        Partido partido;
        partido.ronda = 1;
        partido.numero = numero;
        partido.equipoA = i;
        partido.equipoB = i + 1;
        partido.marcadorA = 0;
        partido.marcadorB = 0;
        partido.ganador = -1;
        partido.jugado = false;
        partido.bye = false;
        primeraRonda.push_back(partido);
        numero++;
    }

    torneo.rondas.push_back(primeraRonda);
    prepararSiguienteRonda(torneo);
}

Torneo crearTorneo() {
    Torneo torneo;
    torneo.reglas = seleccionarReglas();
    torneo.tamanoLlave = 0;
    torneo.byes = 0;
    torneo.rondaActual = 0;
    torneo.creado = true;
    torneo.finalizado = false;
    torneo.campeon = -1;

    int cantidad = leerEntero("\nCantidad de equipos: ", 1, 1024);
    torneo.equipos.clear();
    for (int i = 0; i < cantidad; i++) {
        std::string nombre = leerLineaNoVacia("Nombre del equipo " + std::to_string(i + 1) + ": ");
        Equipo equipo;
        equipo.id = i;
        equipo.nombre = nombre;
        equipo.deporte = torneo.reglas.deporte;
        equipo.modalidad = torneo.reglas.modalidad;
        equipo.favor = 0;
        equipo.contra = 0;
        equipo.victorias = 0;
        equipo.derrotas = 0;
        equipo.enCompetencia = true;
        equipo.campeon = false;
        torneo.equipos.push_back(equipo);
    }

    generarLlaveInicial(torneo);
    return torneo;
}

bool marcadorValidoPorRegla(const ReglasDeporte& reglas, int a, int b) {
    if (a < reglas.minimo || b < reglas.minimo) {
        return false;
    }
    if (a > reglas.maximo || b > reglas.maximo) {
        return false;
    }
    if (!reglas.permiteEmpateEnMarcador && a == b) {
        return false;
    }
    if (reglas.valorGanadorObligatorio > 0) {
        int mayor = std::max(a, b);
        int menor = std::min(a, b);
        return mayor == reglas.valorGanadorObligatorio && menor < reglas.valorGanadorObligatorio;
    }
    return true;
}

void leerMarcador(const Torneo& torneo, const Partido& partido, int& marcadorA, int& marcadorB) {
    bool valido = false;
    while (!valido) {
        std::cout << "\nIngrese " << torneo.reglas.unidadMarcador << " de "
                  << nombreEquipo(torneo, partido.equipoA) << ": ";
        marcadorA = leerEntero("", torneo.reglas.minimo, torneo.reglas.maximo);

        std::cout << "Ingrese " << torneo.reglas.unidadMarcador << " de "
                  << nombreEquipo(torneo, partido.equipoB) << ": ";
        marcadorB = leerEntero("", torneo.reglas.minimo, torneo.reglas.maximo);

        valido = marcadorValidoPorRegla(torneo.reglas, marcadorA, marcadorB);
        if (!valido) {
            std::cout << "Marcador invalido para eliminacion directa de "
                      << torneo.reglas.nombreDeporte << ". ";
            if (torneo.reglas.valorGanadorObligatorio > 0) {
                std::cout << "El ganador debe llegar a "
                          << torneo.reglas.valorGanadorObligatorio << " "
                          << torneo.reglas.unidadMarcador << ".\n";
            } else {
                std::cout << "Debe existir un ganador; no se aceptan empates.\n";
            }
        }
    }
}

void aplicarResultado(Torneo& torneo, Partido& partido, int marcadorA, int marcadorB) {
    partido.marcadorA = marcadorA;
    partido.marcadorB = marcadorB;
    partido.ganador = (marcadorA > marcadorB) ? partido.equipoA : partido.equipoB;
    int perdedor = (partido.ganador == partido.equipoA) ? partido.equipoB : partido.equipoA;
    partido.jugado = true;

    Equipo& equipoA = torneo.equipos[partido.equipoA];
    Equipo& equipoB = torneo.equipos[partido.equipoB];
    equipoA.favor += marcadorA;
    equipoA.contra += marcadorB;
    equipoB.favor += marcadorB;
    equipoB.contra += marcadorA;

    torneo.equipos[partido.ganador].victorias++;
    torneo.equipos[perdedor].derrotas++;
    torneo.equipos[perdedor].enCompetencia = false;
}

void registrarResultados(Torneo& torneo, const std::string& rutaGuardado) {
    if (!torneo.creado) {
        std::cout << "\nPrimero cree un torneo.\n";
        return;
    }

    while (!torneo.finalizado) {
        prepararSiguienteRonda(torneo);
        if (torneo.finalizado) {
            break;
        }

        std::vector<Partido>& ronda = torneo.rondas[torneo.rondaActual];
        if (rondaCompletada(ronda)) {
            prepararSiguienteRonda(torneo);
            continue;
        }

        int totalRondas = totalRondasPorLlave(torneo.tamanoLlave);
        std::cout << "\n=== " << nombreRonda(torneo.rondaActual, totalRondas) << " ===\n";
        std::vector<int> pendientes;
        for (int i = 0; i < static_cast<int>(ronda.size()); i++) {
            if (!ronda[i].jugado) {
                pendientes.push_back(i);
                std::cout << pendientes.size() << ". Partido " << ronda[i].numero
                          << ": " << nombreEquipo(torneo, ronda[i].equipoA)
                          << " vs " << nombreEquipo(torneo, ronda[i].equipoB) << "\n";
            }
        }

        if (pendientes.empty()) {
            prepararSiguienteRonda(torneo);
            continue;
        }

        std::cout << "0. Volver al menu principal\n";
        int opcion = leerEntero("Seleccione partido a registrar: ", 0, static_cast<int>(pendientes.size()));
        if (opcion == 0) {
            return;
        }

        int indicePartido = pendientes[opcion - 1];
        Partido& partido = ronda[indicePartido];
        int marcadorA = 0;
        int marcadorB = 0;
        leerMarcador(torneo, partido, marcadorA, marcadorB);
        aplicarResultado(torneo, partido, marcadorA, marcadorB);

        std::cout << "Ganador: " << nombreEquipo(torneo, partido.ganador) << "\n";
        prepararSiguienteRonda(torneo);
        guardarTorneoOficial(torneo, rutaGuardado);
        std::cout << "Progreso guardado en " << rutaGuardado << ".\n";
    }

    if (torneo.finalizado && torneo.campeon >= 0) {
        guardarTorneoOficial(torneo, rutaGuardado);
        std::cout << "\nTorneo finalizado. Campeon: " << nombreEquipo(torneo, torneo.campeon) << "\n";
    }
}

void mostrarMenu() {
    std::cout << "\n===== MEGA GESTOR DE TORNEOS MULTIDEPORTE =====\n";
    std::cout << "1. Crear nuevo torneo\n";
    std::cout << "2. Registrar resultados\n";
    std::cout << "3. Ver estado de llaves\n";
    std::cout << "4. Guardar torneo_oficial.txt\n";
    std::cout << "5. Salir\n";
}

int main() {
    const std::string rutaGuardado = "torneo_oficial.txt";
    Torneo torneo;
    torneo.tamanoLlave = 0;
    torneo.byes = 0;
    torneo.rondaActual = 0;
    torneo.creado = false;
    torneo.finalizado = false;
    torneo.campeon = -1;

    bool salir = false;
    while (!salir) {
        mostrarMenu();
        int opcion = leerEntero("Opcion: ", 1, 5);
        if (opcion == 1) {
            torneo = crearTorneo();
            guardarTorneoOficial(torneo, rutaGuardado);
            std::cout << "\nLlave generada. Byes calculados: " << torneo.byes
                      << ". Guardado inicial en " << rutaGuardado << ".\n";
            if (torneo.finalizado && torneo.campeon >= 0) {
                std::cout << "Con un solo equipo, el campeon es: "
                          << nombreEquipo(torneo, torneo.campeon) << "\n";
            }
        } else if (opcion == 2) {
            registrarResultados(torneo, rutaGuardado);
        } else if (opcion == 3) {
            imprimirResumen(torneo);
        } else if (opcion == 4) {
            guardarTorneoOficial(torneo, rutaGuardado);
            std::cout << "Guardado en " << rutaGuardado << ".\n";
        } else if (opcion == 5) {
            salir = true;
        }
    }

    std::cout << "Hasta luego.\n";
    return 0;
}
