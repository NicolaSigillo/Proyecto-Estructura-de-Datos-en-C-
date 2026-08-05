#include <iostream>
#include <string.h>
#include <cstdlib>
using namespace std;

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

// Funcion para validar si una cadena es un numero float valido
bool esFloatValido( char* str) {
bool puntoDecimal = false;
bool digitosAntesPunto = false;
bool digitosDespuesPunto = false;
int i = 0;

// Saltar espacios al inicio
while (isspace(str[i])) i++;

// Verificar signo opcional
if (str[i] == '+' || str[i] == '-') i++;

// Verificar digitos antes del punto decimal
while (isdigit(str[i])) {
i++;
digitosAntesPunto = true;
}

// Verificar punto decimal
if (str[i] == '.') {
puntoDecimal = true;
i++;
}

// Verificar digitos despues del punto decimal
while (isdigit(str[i])) {
i++;
digitosDespuesPunto = true;
}

// Si no hay digitos ni antes ni despues del punto, no es valido
if (!digitosAntesPunto && !digitosDespuesPunto) {
return false;
}

// Saltar espacios al final
while (isspace(str[i])) i++;

// Debe llegar al final de la cadena
return str[i] == '\0';
}

// Funcion para convertir string a float manualmente
float stringAFloat( char* str) {
float signo = 1.0f;
float valor = 0.0f;
float fraccion = 1.0f;
bool enFraccion = false;
int i = 0;

// Saltar espacios
while (isspace(str[i])) i++;

// Manejar signo
if (str[i] == '+') {
i++;
} else if (str[i] == '-') {
signo = -1.0f;
i++;
}

// Parte entera
while (isdigit(str[i])) {
valor = valor * 10.0f + (str[i] - '0');
i++;
}

// Parte decimal
if (str[i] == '.') {
enFraccion = true;
i++;
while (isdigit(str[i])) {
fraccion *= 0.1f;
valor += (str[i] - '0') * fraccion;
i++;
}
}

return signo * valor;
}

float obtenerFloatValido( const char *mensaje) {
char buffer[100];
float valor;

while (true) {
cout << mensaje;

if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
cout << "Error leyendo la entrada. Intenta de nuevo." << "\n";
continue;
}

buffer[strcspn(buffer, "\n")] = '\0';

if (!esFloatValido(buffer)) {
cout << "Error: Ingresa un valor numerico valido. Por favor, intenta de nuevo." << "\n";
continue;
}

valor = stringAFloat(buffer);

if (valor <= 0) {
cout << "Error: El valor debe ser mayor que cero. Por favor, intenta de nuevo." << "\n";
} else {
return valor;
}
}
}

void obtenerLineaTexto(char* buffer, int tamano) {
    if (fgets(buffer, tamano, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    buffer[strcspn(buffer, "\n")] = '\0';

    if (strchr(buffer, '\n') == NULL && strlen(buffer) == tamano - 1) {
        clearInputBuffer();
    }
}

struct DGbanco {
    int codbanco;
    char descripcion[11];
    DGbanco *prox;
};

struct DGtransac {
    int direccion; // 0: receptor, 1: emisor
    int cedula;
    int bancoReceptor;
    float monto;
    int codOperacion;
    char fecha[11]; // formato DD/MM/AAAA
    char hora[6];   // formato HH:MM
    DGtransac *ptraprox;
};

struct DGper {
    int cedula;
    char nombre[31];
    char telefono[11];
    DGbanco *banco;
    DGper *prox;
    DGtransac *ptran; // Nueva lista de transacciones
};

int obtenerLongitud(int n) {
    int lg = 0;
    if (n == 0) return 1;
    while (n != 0) {
        n /= 10;
        lg++;
    }
    return lg;
}

int obtenerEnteroValido( const char *mensaje) {
    long valor_leido;
    char buffer[100];
    char *endptr;

    while (true) {
        cout << mensaje;
        
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            cout << "Error leyendo la entrada. Intenta de nuevo." << "\n";
            continue; 
        }

        buffer[strcspn(buffer, "\n")] = '\0';

        valor_leido = strtol(buffer, &endptr, 10);

        if (endptr == buffer || *endptr != '\0') {
            cout << "Error: Ingresa un valor numerico entero valido. Por favor, intenta de nuevo." << "\n";
        } else {
            return (int)valor_leido;
        }
    }
}


 const char* truncarTexto( const char* texto, int maxLongitud) {
    static char buffer[50];
    if (strlen(texto) <= (size_t)maxLongitud) {
        return texto;
    }
    strncpy(buffer, texto, maxLongitud - 3);
    buffer[maxLongitud - 3] = '\0';
    strcat(buffer, "---");
    return buffer;
}

void ListaPer(DGper *p) {
    DGper* ax = p;
    if (ax == NULL) {
        cout << "La lista de personas esta vacia." << "\n";
        getchar();
        return;
    }

    cout << "\n\t\tLISTA DE PERSONAS\n";
    cout << "CEDULA    NOMBRE                             TELEFONO" << "\n";
    cout << "----------------------------------------------------" << "\n";

    while (ax != NULL) {
        cout << ax->cedula;
        int lg = obtenerLongitud(ax->cedula);
        int ec = 0;
        while (ec < (10 - lg)) {
            cout << " ";
            ec++;
        }

        cout << ax->nombre;
        int en = 0;
        while (en < (35 - strlen(ax->nombre))) {
            cout << " ";
            en++;
        }

        cout << ax->telefono << "\n";
        ax = ax->prox;
    }
    cout << "\n<Pulse cualquier tecla para volver al menu anterior>";
    getchar();
}

DGbanco* buscarBanco(DGbanco* Ban, int codigo) {
    DGbanco* ax = Ban;
    while (ax != NULL) {
        if (ax->codbanco == codigo) {
            return ax;
        }
        ax = ax->prox;
    }
    return NULL;
}

bool BancoAsociado(DGper* cliente, int codigoBanco) {
    DGbanco* ax = cliente->banco;
    while (ax != NULL) {
        if (ax->codbanco == codigoBanco) {
            return true;
        }
        ax = ax->prox;
    }
    return false;
}

void agregarBancoCliente(DGper* cliente, DGbanco* bancoPrincipal) {
    if (bancoPrincipal != NULL) {
        if (!BancoAsociado(cliente, bancoPrincipal->codbanco)) {
            DGbanco* nuevoBancoAsociado = new DGbanco;
            nuevoBancoAsociado->codbanco = bancoPrincipal->codbanco;
            strcpy(nuevoBancoAsociado->descripcion, bancoPrincipal->descripcion);
            nuevoBancoAsociado->prox = cliente->banco;
            cliente->banco = nuevoBancoAsociado;
            cout << "Banco " << nuevoBancoAsociado->descripcion << " agregado a la lista personal." << "\n";
        } else {
            cout << "El banco " << bancoPrincipal->descripcion << " ya esta asociado." << "\n";
        }
    } else {
        cout << "Codigo de banco invalido." << "\n";
    }
}

void eliminarBancoCliente(DGper* cliente, int codigoBanco) {
    DGbanco* actual = cliente->banco;
    DGbanco* anterior = NULL;
    bool encontrado = false;

    while (actual != NULL) {
        if (actual->codbanco == codigoBanco) {
            encontrado = true;
            if (anterior == NULL) {
                cliente->banco = actual->prox;
            } else {
                anterior->prox = actual->prox;
            }
            cout << "Banco con codigo " << codigoBanco << " eliminado de la lista personal." << "\n";
            delete actual; 
            break;
        }
        anterior = actual;
        actual = actual->prox;
    }

    if (!encontrado) {
        cout << "El banco con codigo " << codigoBanco << " no esta asociado a este cliente." << "\n";
    }
}

void modificarTelefonoPersona(DGper** p) {
    int cedmod;
    char nt[12];
    DGper* ax = *p;
    bool buscar = false;
    char con;
    cedmod=obtenerEnteroValido("Ingrese la cedula de la persona cuyo telefono desea modificar: ");
    while (ax != NULL) {
        if (ax->cedula == cedmod) {
            buscar = true;
            cout << "\nDatos de la persona encontrada:\n";
            cout << "Nombre: " << ax->nombre << "\n";
            cout << "Telefono actual: " << ax->telefono << "\n";

            cout << "Ingrese el nuevo telefono: ";
            obtenerLineaTexto(nt, 12);

            cout << "¿Confirma el nuevo numero (S/N)? ";
            cin >> con;
            clearInputBuffer();

            if (con == 'S' || con == 's') {
                strcpy(ax->telefono, nt);
                cout << "\nTelefono de " << ax->nombre << " modificado exitosamente a " << ax->telefono << "." << "\n";
            } else {
                cout << "\nModificacion cancelada." << "\n";
            }
            break;
        }
        ax = ax->prox;
    }

    if (!buscar) {
        cout << "\nNo se encontro ninguna persona con la cedula " << cedmod << "." << "\n";
    }

    cout << "\n<Pulse cualquier tecla para volver al menu anterior>";
    getchar();
}

bool cedulaExiste(DGper* lista, int cedula) {
    DGper* temp = lista;
    while (temp != NULL) {
        if (temp->cedula == cedula) {
            return true;
        }
        temp = temp->prox;
    }
    return false;
}

void agregarPersona(DGper **lp, DGbanco *lb, int cedula,  char* nombre,  char* telefono) {
    if (cedulaExiste(*lp, cedula)) {
        cout << "Error: La cedula " << cedula << " ya existe en la lista." << "\n";
        return;
    }

    DGper* ax = new DGper;
    ax->cedula = cedula;
    strcpy(ax->nombre, nombre);
    strcpy(ax->telefono, telefono);
    ax->prox = NULL;
    ax->banco = NULL; 
    ax->ptran = NULL; // Inicializar lista de transacciones vacia

    DGbanco *mercancial = buscarBanco(lb, 1);
    if (mercancial != NULL) {
        DGbanco* BancoAsociado = new DGbanco;
        BancoAsociado->codbanco = mercancial->codbanco;
        strcpy(BancoAsociado->descripcion, mercancial->descripcion);
        BancoAsociado->prox = NULL;
        ax->banco = BancoAsociado; 
    } else {
        cout << "Error: Banco Mercancial no encontrado en la lista de bancos." << "\n";
        delete ax;
        return;
    }

    DGper *t = *lp;
    DGper *at = NULL;

    if (t == NULL) {
        *lp = ax;
    } else {
        while (t->prox != NULL) {
            t = t->prox;
        }
        t->prox = ax;
    }
}

void eliminarPersona(DGper** p) {
    int cedEliminar;
    DGper* ax = *p;
    DGper* t = NULL;
    bool en = false;
    char con;
   
    cedEliminar = obtenerEnteroValido("Ingrese la cedula de la persona que desea eliminar: " );

    while (ax != NULL) {
        if (ax->cedula == cedEliminar) {
            en = true;
            cout << "\nDatos de la persona a eliminar:\n";
            cout << "Cedula: " << ax->cedula << "\n";
            cout << "Nombre: " << ax->nombre << "\n";
            cout << "Telefono actual: " << ax->telefono << "\n";

            cout << "¿Esta seguro que desea eliminar a esta persona (S/N)? ";
            cin >> con;
            clearInputBuffer();
            if (con == 'S' || con == 's') {
                if (t == NULL) {
                    *p = ax->prox;
                } else {
                    t->prox = ax->prox;
                }
                // Liberar la lista de bancos asociados
                DGbanco* actualBanco = ax->banco;
                DGbanco* siguienteBanco = NULL;
                while (actualBanco != NULL) {
                    siguienteBanco = actualBanco->prox;
                    delete actualBanco;
                    actualBanco = siguienteBanco;
                }
                // Liberar la lista de transacciones
                DGtransac* actualTrans = ax->ptran;
                DGtransac* siguienteTrans = NULL;
                while (actualTrans != NULL) {
                    siguienteTrans = actualTrans->ptraprox;
                    delete actualTrans;
                    actualTrans = siguienteTrans;
                }
                delete ax;
                cout << "\nPersona con cedula " << cedEliminar << " eliminada exitosamente." << "\n";
            } else {
                cout << "\nEliminacion cancelada." << "\n";
            }
            break;
        }
        t = ax;
        ax = ax->prox;
    }
    if (!en) {
        cout << "\nNo se encontro ninguna persona con la cedula " << cedEliminar << "." << "\n";
    }
    cout << "\n<Pulse cualquier tecla para volver al menu anterior>";
    getchar();
}

void MostrarB(DGbanco *p) {
    DGbanco *ax= p;
    while (ax!=NULL){
        cout << " " << ax->codbanco << ", " << ax->descripcion << "\n";
        ax=ax->prox;
    };
}

void eliminarReferenciasBanco(DGper** Per, int codigoBancoEliminado) {
    DGper* personaActual = *Per;
    while (personaActual != NULL) {
        DGbanco* bancoAsociadoActual = personaActual->banco;
        DGbanco* bancoAsociadoAnterior = NULL;
        while (bancoAsociadoActual != NULL) {
            if (bancoAsociadoActual->codbanco == codigoBancoEliminado) {
                if (bancoAsociadoAnterior == NULL) {
                    personaActual->banco = bancoAsociadoActual->prox;
                } else {
                    bancoAsociadoAnterior->prox = bancoAsociadoActual->prox;
                }
                DGbanco* tempBancoAEliminar = bancoAsociadoActual;
                bancoAsociadoActual = bancoAsociadoActual->prox;
                delete tempBancoAEliminar;
            } else {
                bancoAsociadoAnterior = bancoAsociadoActual;
                bancoAsociadoActual = bancoAsociadoActual->prox;
            }
        }
        personaActual = personaActual->prox;
    }
}

void agregarBancoAlFinal(struct DGbanco** lista, int codigo,  char* descripcion) {
    if (buscarBanco(*lista, codigo) != NULL) {
        printf("Error: El codigo de banco %d ya existe.\n", codigo);
        return;
    }
    struct DGbanco* nuevoBanco = new DGbanco;
    if (nuevoBanco == NULL) {
        exit(EXIT_FAILURE);
    }
    nuevoBanco->codbanco = codigo;
    strncpy(nuevoBanco->descripcion, descripcion, 10); 
    nuevoBanco->descripcion[10] = '\0';
    nuevoBanco->prox = NULL;

    if (*lista == NULL) {
        *lista = nuevoBanco;
    } else {
        struct DGbanco* ultimo = *lista;
        while (ultimo->prox != NULL) {
            ultimo = ultimo->prox;
        }
        ultimo->prox = nuevoBanco;
    }
}

void leerArchivoPersonas( const char* nombreArchivoPersonas, struct DGbanco* listaBancos, struct DGper** cabezaListaPersonas) {
    FILE* archivo = fopen(nombreArchivoPersonas, "r");
    if (archivo == NULL) {
        return;
    }

    char linea[256];

    while (fgets(linea, sizeof(linea), archivo)) {
        char *token;
        char *rest = linea;
        int cedula;
        char nombre[31];
        char telefono[11];
        int codigoBanco;

        // Parsear la cedula
        token = strtok(rest, "-");
        if (token != NULL) {
            cedula = atoi(token);
            rest = rest + strlen(token) + 1;
        } else {
            continue;
        }

        // Parsear el nombre
        token = strtok(NULL, "-");
        if (token != NULL) {
            strncpy(nombre, token, 30);
            nombre[30] = '\0';
            rest = rest + strlen(token) + 1;
        } else {
            continue;
        }

        // Parsear el telefono
        token = strtok(NULL, "-");
        if (token != NULL) {
            strncpy(telefono, token, 10);
            telefono[10] = '\0';
            rest = rest + strlen(token) + 1;
        } else {
            continue;
        }

        // Agregar a la persona a la lista (esto agregara Mercantil por defecto)
        agregarPersona(cabezaListaPersonas, listaBancos, cedula, nombre, telefono);

        // Buscar la persona recien agregada para añadirle los demas bancos
        DGper* personaRecienAgregada = NULL;
        DGper* tempPersona = *cabezaListaPersonas;
        while (tempPersona != NULL) {
            if (tempPersona->cedula == cedula) {
                personaRecienAgregada = tempPersona;
                break;
            }
            tempPersona = tempPersona->prox;
        }

        // Si se encontro a la persona, procesar los bancos adicionales
        if (personaRecienAgregada != NULL) {
            // Procesar los codigos de banco restantes
            token = strtok(rest, "-");
            while (token != NULL) {
                codigoBanco = atoi(token);
                if (codigoBanco != 1) { 
                    struct DGbanco* bancoEncontrado = buscarBanco(listaBancos, codigoBanco);
                    if (bancoEncontrado != NULL) {
                        agregarBancoCliente(personaRecienAgregada, bancoEncontrado);
                    } else {
                        printf("Advertencia: Codigo de banco %d no encontrado para la persona %d.\n", codigoBanco, cedula);
                    }
                }
                token = strtok(NULL, "-");
            }
        }
    }

    fclose(archivo);
}

void guardarArchivoBancos( const char* nombreArchivo, struct DGbanco* lista) {
    FILE* archivo = fopen(nombreArchivo, "w"); 
    if (archivo == NULL) {
        return;
    }

    struct DGbanco* actual = lista;
    while (actual != NULL) {
        fprintf(archivo, "%d %s\n", actual->codbanco, actual->descripcion);
        actual = actual->prox;
    }

    fclose(archivo);
}

void guardarArchivoPersonas( const char* nombreArchivo, struct DGper* listaPersonas) {
    FILE* archivo = fopen(nombreArchivo, "w"); 
    if (archivo == NULL) {
        return;
    }

    struct DGper* actualPersona = listaPersonas;
    while (actualPersona != NULL) {
        fprintf(archivo, "%d-%s-%s", actualPersona->cedula, actualPersona->nombre, actualPersona->telefono);

        struct DGbanco* actualBanco = actualPersona->banco;
        while (actualBanco != NULL) {
            fprintf(archivo, "-%d", actualBanco->codbanco);
            actualBanco = actualBanco->prox;
        }
        fprintf(archivo, "\n"); 
        actualPersona = actualPersona->prox;
    }

    fclose(archivo);
}

void leerArchivoBancos( const char* nombreArchivo, struct DGbanco** lista) {
    FILE* archivo = fopen(nombreArchivo, "r");
    if (archivo == NULL) {
        perror("Error al abrir el archivo"); 
        guardarArchivoBancos(nombreArchivo, *lista); 
        return;
    }

    // Comprueba si el archivo esta vacio
    fseek(archivo, 0, SEEK_END);
    if (ftell(archivo) == 0) {
        cout << "El archivo de bancos esta vacio. Creando bancos por defecto..." << "\n";
        fclose(archivo);
        guardarArchivoBancos(nombreArchivo, *lista); 
        return;
    }
    fseek(archivo, 0, SEEK_SET); 

    int codigo;
    char descripcion[12];
    int itemsLeidos;

    // Bucle de lectura
    while ((itemsLeidos = fscanf(archivo, "%d %11s", &codigo, descripcion)) != EOF) {
        if (itemsLeidos == 2) { 
            agregarBancoAlFinal(lista, codigo, descripcion); 
        } else if (itemsLeidos == 1) { 
            int c;
            while ((c = fgetc(archivo)) != '\n' && c != EOF); 
        } else if (itemsLeidos == 0) { 
            int c;
            while ((c = fgetc(archivo)) != '\n' && c != EOF); 
        } else {
            break; 
        }
    }

    if (ferror(archivo)) { 
        perror("Error de lectura durante el proceso de archivo"); 
    } else if (feof(archivo)) { 
    }

    fclose(archivo); 
}

void agregarTransaccion(DGper** listaPersonas, DGbanco* listaBancos, int cedulaEmisor, int cedulaReceptor, int bancoReceptor, float monto, int codOperacion,  char* fecha,  char* hora) {
    // Buscar emisor y receptor
    DGper* emisor = NULL;
    DGper* receptor = NULL;
    DGper* temp = *listaPersonas;
    
    while (temp != NULL) {
        if (temp->cedula == cedulaEmisor) emisor = temp;
        if (temp->cedula == cedulaReceptor) receptor = temp;
        temp = temp->prox;
    }
    
    if (emisor == NULL || receptor == NULL) {
        cout << "Error: Emisor o receptor no encontrado." << "\n";
        return;
    }
    
    // Crear transaccion para el emisor (direccion 1)
    DGtransac* transEmisor = new DGtransac;
    transEmisor->direccion = 1;
    transEmisor->cedula = cedulaReceptor;
    transEmisor->bancoReceptor = bancoReceptor;
    transEmisor->monto = monto;
    transEmisor->codOperacion = codOperacion;
    strcpy(transEmisor->fecha, fecha);
    strcpy(transEmisor->hora, hora);
    transEmisor->ptraprox = emisor->ptran;
    emisor->ptran = transEmisor;
    
    // Crear transaccion para el receptor (direccion 0)
    DGtransac* transReceptor = new DGtransac;
    transReceptor->direccion = 0;
    transReceptor->cedula = cedulaEmisor;
    transReceptor->bancoReceptor = bancoReceptor;
    transReceptor->monto = monto;
    transReceptor->codOperacion = codOperacion;
    strcpy(transReceptor->fecha, fecha);
    strcpy(transReceptor->hora, hora);
    transReceptor->ptraprox = receptor->ptran;
    receptor->ptran = transReceptor;
    
    cout << "Transaccion registrada exitosamente." << "\n";
}

void guardarTransacciones( const char* nombreArchivo, DGper* listaPersonas) {
    FILE* archivo = fopen(nombreArchivo, "w");
    if (archivo == NULL) return;
    
    DGper* actualPersona = listaPersonas;
    while (actualPersona != NULL) {
        DGtransac* actualTrans = actualPersona->ptran;
        while (actualTrans != NULL) {
            fprintf(archivo, "%d|%d|%d|%d|%.2f|%d|%s|%s\n",
                    actualTrans->direccion,
                    actualPersona->cedula,
                    actualTrans->cedula,
                    actualTrans->bancoReceptor,
                    actualTrans->monto,
                    actualTrans->codOperacion,
                    actualTrans->fecha,
                    actualTrans->hora);
            actualTrans = actualTrans->ptraprox;
        }
        actualPersona = actualPersona->prox;
    }
    
    fclose(archivo);
}

void leerTransacciones( const char* nombreArchivo, DGper** listaPersonas) {
    FILE* archivo = fopen(nombreArchivo, "r");
    if (archivo == NULL) return;
    
    char linea[256];
    while (fgets(linea, sizeof(linea), archivo)) {
        int direccion, cedulaPersona, cedulaTrans, bancoReceptor, codOperacion;
        float monto;
        char fecha[11], hora[6];
        
        char* token = strtok(linea, "|");
        if (token == NULL) continue;
        direccion = atoi(token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        cedulaPersona = atoi(token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        cedulaTrans = atoi(token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        bancoReceptor = atoi(token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        monto = atof(token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        codOperacion = atoi(token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(fecha, token);
        
        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strcpy(hora, token);
        hora[strcspn(hora, "\n")] = '\0'; // Eliminar salto de linea
        
        // Buscar la persona correspondiente
        DGper* persona = *listaPersonas;
        while (persona != NULL) {
            if (persona->cedula == cedulaPersona) {
                // Crear nueva transaccion
                DGtransac* nuevaTrans = new DGtransac;
                nuevaTrans->direccion = direccion;
                nuevaTrans->cedula = cedulaTrans;
                nuevaTrans->bancoReceptor = bancoReceptor;
                nuevaTrans->monto = monto;
                nuevaTrans->codOperacion = codOperacion;
                strcpy(nuevaTrans->fecha, fecha);
                strcpy(nuevaTrans->hora, hora);
                nuevaTrans->ptraprox = persona->ptran;
                persona->ptran = nuevaTrans;
                break;
            }
            persona = persona->prox;
        }
    }
    
    fclose(archivo);
}

// Función auxiliar para verificar si una referencia ya existe
bool referenciaExiste(DGper* listaPersonas, int referencia) {
    DGper* per = listaPersonas;
    while (per != NULL) {
        DGtransac* trans = per->ptran;
        while (trans != NULL) {
            if (trans->codOperacion == referencia) {
                return true; // Referencia encontrada
            }
            trans = trans->ptraprox;
        }
        per = per->prox;
    }
    return false; // Referencia no existe
}

void realizarPago(DGper* listaPersonas, DGbanco* listaBancos) {
    cout << "\n-------------------------------------------\n";
    cout << "\n\tSISTEMA DIGIPAGO MERCANCIAL\n";
    cout << "\n-------------------------------------------\n";
    cout << "\n\t\t2. REALIZAR PAGO\n";
    cout << "\n-------------------------------------------\n";
    
    int cedulaEmisor = obtenerEnteroValido("Cedula del emisor: ");
    
    // Validar emisor
    DGper* emisor = NULL;
    DGper* temp = listaPersonas;
    while (temp != NULL) {
        if (temp->cedula == cedulaEmisor) {
            emisor = temp;
            break;
        }
        temp = temp->prox;
    }
    
    if (emisor == NULL) {
        cout << "Error: Emisor no encontrado." << "\n";
        cout << "\n<Pulse cualquier tecla para volver al menu anterior>";
        getchar();
        return;
    }
    
    cout << "Nombre del emisor: " << emisor->nombre << "\n";
    
    int cedulaReceptor = obtenerEnteroValido("Cedula del receptor: ");
    
    // Validar receptor
    DGper* receptor = NULL;
    temp = listaPersonas;
    while (temp != NULL) {
        if (temp->cedula == cedulaReceptor) {
            receptor = temp;
            break;
        }
        temp = temp->prox;
    }
    
    if (receptor == NULL) {
        cout << "Error: Receptor no encontrado." << "\n";
        cout << "\n<Pulse cualquier tecla para volver al menu anterior>";
        getchar();
        return;
    }
    
    cout << "Nombre del receptor: " << receptor->nombre << "\n";
    
    
    char telefonoDestino[11];
    cout << "Telefono destino: ";
    obtenerLineaTexto(telefonoDestino, 11);

	    // Mostrar bancos asociados al receptor
    cout << "\nBancos asociados al receptor:\n";
    DGbanco* bancoAsociado = receptor->banco;
    while (bancoAsociado != NULL) {
        cout << "Codigo: " << bancoAsociado->codbanco << " - " << bancoAsociado->descripcion << "\n";
        bancoAsociado = bancoAsociado->prox;
    }
    
    int bancoDestino = obtenerEnteroValido("Banco destino: ");
    // Validar banco
	
    if (!(BancoAsociado(receptor, bancoDestino)) || buscarBanco(listaBancos, bancoDestino) == NULL) {
        cout << "Error: Banco destino no valido." << "\n";
        cout << "\n<Pulse cualquier tecla para volver al menu anterior>";
        getchar();
        return;
    }
    

    float monto = obtenerFloatValido("Monto Bs: ");
    
    if (monto <= 0) {
        cout << "Error: Monto debe ser mayor que cero." << "\n";
        cout << "\n<Pulse cualquier tecla para volver al menu anterior>";
        getchar();
        return;
    }
    
   int referencia = obtenerEnteroValido("Numero referencia: ");
    
    // Validar que la referencia no exista
    if (referenciaExiste(listaPersonas, referencia)) {
        cout << "Error: El numero de referencia ya existe. Por favor, use un numero unico." << "\n";
        cout << "\n<Pulse cualquier tecla para volver al menu anterior>";
        getchar();
        return; // Salir de la funcin sin realizar el pago
    }
    
    char fecha[11];
    cout << "Fecha (DD/MM/AAAA): ";
    obtenerLineaTexto(fecha, 11);
    
    char hora[6];
    cout << "Hora (HH:MM): ";
    obtenerLineaTexto(hora, 6);
    
    cout << "\n(O salir sin realizar, 1 enviar)\n";
    int opcion = obtenerEnteroValido("Su opcion: ");
    
    if (opcion == 1) {
        agregarTransaccion(&listaPersonas, listaBancos, cedulaEmisor, cedulaReceptor, bancoDestino, monto, referencia, fecha, hora);
        guardarTransacciones("transacciones.txt", listaPersonas);
    }
    
    cout << "\n<Pulse cualquier tecla para volver al menu anterior>";
    getchar();
}

void mostrarTransaccionesPersona(DGper* persona) {
    if (persona == NULL) return;
    
    cout << "\nTransacciones para " << persona->nombre << " (C.I. " << persona->cedula << "):\n";
    cout << "----------------------------------------------------\n";
    
    DGtransac* trans = persona->ptran;
    int contador = 1;
    
    while (trans != NULL) {
        cout << contador++ << ". ";
        if (trans->direccion == 0) {
            cout << "Recibio de: ";
        } else {
            cout << "Envio a: ";
        }
        
        // Buscar nombre de la otra persona
        DGper* temp = persona;
        while (temp != NULL) {
            if (temp->cedula == trans->cedula) {
                cout << temp->nombre;
                break;
            }
            temp = temp->prox;
        }
        
        cout << " | Monto: " << trans->monto << " Bs";
        cout << " | Banco: ";
        DGbanco* banco = buscarBanco(persona->banco, trans->bancoReceptor);
        if (banco != NULL) {
            cout << banco->descripcion;
        } else {
            cout << "Desconocido";
        }
        cout << " | Fecha: " << trans->fecha;
        cout << " | Hora: " << trans->hora;
        cout << " | Ref: " << trans->codOperacion << "\n";
        
        trans = trans->ptraprox;
    }
    
    if (contador == 1) {
        cout << "No hay transacciones registradas.\n";
    }
    
    cout << "----------------------------------------------------\n";
}

void consultarTransaccion(DGper* listaPersonas) {
    int codigo = obtenerEnteroValido("Ingrese codigo de operacion: ");
    
    DGper* persona = listaPersonas;
    bool encontrada = false;
    
    while (persona != NULL) {
        DGtransac* trans = persona->ptran;
        while (trans != NULL) {
            if (trans->codOperacion == codigo) {
                encontrada = true;
                cout << "\nDetalles de la transaccion:\n";
                cout << "Codigo de operacion: " << codigo << "\n";
                cout << "Fecha: " << trans->fecha << "\n";
                cout << "Hora: " << trans->hora << "\n";
                cout << "Monto: " << trans->monto << " Bs" << "\n";
                
                DGbanco* banco = buscarBanco(persona->banco, trans->bancoReceptor);
                cout << "Banco destino: ";
                if (banco != NULL) {
                    cout << banco->descripcion;
                } else {
                    cout << "Desconocido";
                }
                cout << "\n";
                
                if (trans->direccion == 0) {
                    cout << "Tipo: Recepcion" << "\n";
                    cout << "Emisor: ";
                } else {
                    cout << "Tipo: Envio" << "\n";
                    cout << "Receptor: ";
                }
                
                // Buscar nombre de la otra persona
                DGper* otraPersona = listaPersonas;
                while (otraPersona != NULL) {
                    if (otraPersona->cedula == trans->cedula) {
                        cout << otraPersona->nombre << " (C.I. " << trans->cedula << ")" << "\n";
                        break;
                    }
                    otraPersona = otraPersona->prox;
                }
                
                cout << "Realizada por: " << persona->nombre << " (C.I. " << persona->cedula << ")" << "\n";
                
                cout << "\n<Pulse cualquier tecla para continuar>";
                getchar();
                return;
            }
            trans = trans->ptraprox;
        }
        persona = persona->prox;
    }
    
    if (!encontrada) {
        cout << "No se encontro ninguna transaccion con ese codigo de operacion." << "\n";
    }
    
    cout << "\n<Pulse cualquier tecla para volver al menu anterior>";
    getchar();
}

void eliminarTransaccion(DGper** listaPersonas) {
    int codigo = obtenerEnteroValido("Ingrese codigo de operacion a eliminar: ");
    
    bool encontrada = false;
    DGtransac* transAEliminar[2] = {NULL, NULL}; // Para almacenar ambas transacciones (emisor y receptor)
    DGper* personasAEliminar[2] = {NULL, NULL}; // Personas asociadas
    
    // Buscar en todas las personas
    DGper* persona = *listaPersonas;
    while (persona != NULL) {
        DGtransac* trans = persona->ptran;
        DGtransac* anterior = NULL;
        
        while (trans != NULL) {
            if (trans->codOperacion == codigo) {
                encontrada = true;
                
                // Almacenar transaccion y persona
                if (trans->direccion == 1) { // Es del emisor
                    transAEliminar[0] = trans;
                    personasAEliminar[0] = persona;
                } else { // Es del receptor
                    transAEliminar[1] = trans;
                    personasAEliminar[1] = persona;
                }
            }
            
            anterior = trans;
            trans = trans->ptraprox;
        }
        
        persona = persona->prox;
    }
    
    if (!encontrada) {
        cout << "No se encontro ninguna transaccion con ese codigo de operacion." << "\n";
        cout << "\n<Pulse cualquier tecla para volver al menu anterior>";
        getchar();
        return;
    }
    
    // Mostrar detalles de la transaccion
    cout << "\nTransaccion encontrada:\n";
    cout << "Codigo: " << transAEliminar[0]->codOperacion << "\n";
    cout << "Fecha: " << transAEliminar[0]->fecha << "\n";
    cout << "Monto: " << transAEliminar[0]->monto << " Bs" << "\n";
    
    char confirmacion;
    cout << "¿Esta seguro que desea eliminar esta transaccion? (S/N): ";
    cin >> confirmacion;
    clearInputBuffer();
    
    if (confirmacion == 'S' || confirmacion == 's') {
        // Eliminar ambas transacciones
        for (int i = 0; i < 2; i++) {
            if (transAEliminar[i] && personasAEliminar[i]) {
                DGtransac* trans = personasAEliminar[i]->ptran;
                DGtransac* anterior = NULL;
                
                while (trans != NULL) {
                    if (trans == transAEliminar[i]) {
                        if (anterior == NULL) {
                            personasAEliminar[i]->ptran = trans->ptraprox;
                        } else {
                            anterior->ptraprox = trans->ptraprox;
                        }
                        DGtransac* tempBancoAEliminar = trans;
                        trans = trans->ptraprox;
                        delete tempBancoAEliminar;
                    } else {
                        anterior = trans;
                        trans = trans->ptraprox;
                    }
                }
            }
        }
        cout << "Transaccion eliminada exitosamente de ambos registros." << "\n";
    } else {
        cout << "Eliminacion cancelada." << "\n";
    }
    
    cout << "\n<Pulse cualquier tecla para volver al menu anterior>";
    getchar();
}

// Estructuras auxiliares para reportes
struct TransaccionReporte {
    int codOperacion;
    int cedulaEmisor;
    char nombreEmisor[31];
    int cedulaReceptor;
    char nombreReceptor[31];
    int bancoReceptor;
    float monto;
    char fecha[11];
    char hora[6];
};

struct TotalRecepcion {
    int banco;
    int cedula;
    float total;
    TotalRecepcion* next;
};

// Funciones auxiliares para reportes
int convertirFechaANumero( char* fecha) {
    int d, m, a;
    if (sscanf(fecha, "%d/%d/%d", &d, &m, &a) != 3) {
        return 0;
    }
    return a * 10000 + m * 100 + d;
}

void swap(TransaccionReporte &a, TransaccionReporte &b) {
    TransaccionReporte temp = a;
    a = b;
    b = temp;
}

TransaccionReporte* recolectarTransaccionesEnvio(DGper* listaPersonas, int &totalTrans) {
    totalTrans = 0;
    DGper* per = listaPersonas;
    while (per) {
        DGtransac* trans = per->ptran;
        while (trans) {
            if (trans->direccion == 1) {
                totalTrans++;
            }
            trans = trans->ptraprox;
        }
        per = per->prox;
    }

    if (totalTrans == 0) {
        return NULL;
    }

    TransaccionReporte* arr = new TransaccionReporte[totalTrans];
    int index = 0;
    per = listaPersonas;
    while (per && index < totalTrans) {
        DGtransac* trans = per->ptran;
        while (trans && index < totalTrans) {
            if (trans->direccion == 1) {
                TransaccionReporte &t = arr[index];
                t.codOperacion = trans->codOperacion;
                t.cedulaEmisor = per->cedula;
                strncpy(t.nombreEmisor, per->nombre, 30);
                t.nombreEmisor[30] = '\0';
                t.cedulaReceptor = trans->cedula;
                
                DGper* receptor = listaPersonas;
                while (receptor) {
                    if (receptor->cedula == trans->cedula) {
                        strncpy(t.nombreReceptor, receptor->nombre, 30);
                        t.nombreReceptor[30] = '\0';
                        break;
                    }
                    receptor = receptor->prox;
                }
                if (!receptor) {
                    strcpy(t.nombreReceptor, "Desconocido");
                }
                
                t.bancoReceptor = trans->bancoReceptor;
                t.monto = trans->monto;
                strcpy(t.fecha, trans->fecha);
                strcpy(t.hora, trans->hora);
                index++;
            }
            trans = trans->ptraprox;
        }
        per = per->prox;
    }
    return arr;
}

// Implementacion de reportes mejorados
void mostrarReporteGeneralOrdenadoPorFecha(DGper* listaPersonas, DGbanco* listaBancos,  char* fechaInicio,  char* fechaFin) {
    int totalTrans;
    TransaccionReporte* arr = recolectarTransaccionesEnvio(listaPersonas, totalTrans);
    if (!arr || totalTrans == 0) {
        cout << "No hay transacciones." << "\n";
        return;
    }

    int fechaIni = convertirFechaANumero(fechaInicio);
    int fechaFinNum = convertirFechaANumero(fechaFin);
    int contador = 0;

    for (int i = 0; i < totalTrans; i++) {
        int fechaTrans = convertirFechaANumero(arr[i].fecha);
        if (fechaTrans >= fechaIni && fechaTrans <= fechaFinNum) {
            contador++;
        }
    }

    if (contador == 0) {
        cout << "No hay transacciones en el rango especificado." << "\n";
        delete[] arr;
        return;
    }

    TransaccionReporte* filtradas = new TransaccionReporte[contador];
    int j = 0;
    for (int i = 0; i < totalTrans; i++) {
        int fechaTrans = convertirFechaANumero(arr[i].fecha);
        if (fechaTrans >= fechaIni && fechaTrans <= fechaFinNum) {
            filtradas[j++] = arr[i];
        }
    }
    delete[] arr;

    // Ordenar por fecha
    for (int i = 0; i < contador - 1; i++) {
        for (int k = 0; k < contador - i - 1; k++) {
            int fecha1 = convertirFechaANumero(filtradas[k].fecha);
            int fecha2 = convertirFechaANumero(filtradas[k+1].fecha);
            if (fecha1 > fecha2) {
                swap(filtradas[k], filtradas[k+1]);
            } else if (fecha1 == fecha2) {
                if (filtradas[k].codOperacion > filtradas[k+1].codOperacion) {
                    swap(filtradas[k], filtradas[k+1]);
                }
            }
        }
    }

    // Mostrar reporte con formato de tabla mejorado
    cout << "\n|------------|-----------------------|-----------------------|------------|----------------|------------|\n";
    cout << "| Codigo     | Emisor                | Receptor              | Monto (Bs) | Banco          | Fecha      |\n";
    cout << "|------------|-----------------------|-----------------------|------------|----------------|------------|\n";
    
    float totalMonto = 0.0;
    for (int i = 0; i < contador; i++) {
        TransaccionReporte &t = filtradas[i];
        DGbanco* banco = buscarBanco(listaBancos, t.bancoReceptor);
         const char* nombreBanco = banco ? banco->descripcion : "Desconocido";
        
        printf("| %-10d | %-21s | %-21s | %10.2f | %-14s | %-10s |\n",
               t.codOperacion,
               truncarTexto(t.nombreEmisor, 21),
               truncarTexto(t.nombreReceptor, 21),
               t.monto,
               truncarTexto(nombreBanco, 14),
               t.fecha);
        totalMonto += t.monto;
    }
    
    cout << "|------------|-----------------------|-----------------------|------------|----------------|------------|\n";
    printf("| %-66s %15.2f |\n", "Total transacciones:", totalMonto);
    cout << "|------------------------------------------------------------------------------------------------------|\n";

    delete[] filtradas;
}

void mostrarReporteGeneralOrdenadoPorEmisor(DGper* listaPersonas, DGbanco* listaBancos,  char* fechaInicio,  char* fechaFin) {
    int totalTrans;
    TransaccionReporte* arr = recolectarTransaccionesEnvio(listaPersonas, totalTrans);
    if (!arr || totalTrans == 0) {
        cout << "No hay transacciones." << "\n";
        return;
    }

    int fechaIni = convertirFechaANumero(fechaInicio);
    int fechaFinNum = convertirFechaANumero(fechaFin);
    int contador = 0;

    for (int i = 0; i < totalTrans; i++) {
        int fechaTrans = convertirFechaANumero(arr[i].fecha);
        if (fechaTrans >= fechaIni && fechaTrans <= fechaFinNum) {
            contador++;
        }
    }

    if (contador == 0) {
        cout << "No hay transacciones en el rango especificado." << "\n";
        delete[] arr;
        return;
    }

    TransaccionReporte* filtradas = new TransaccionReporte[contador];
    int j = 0;
    for (int i = 0; i < totalTrans; i++) {
        int fechaTrans = convertirFechaANumero(arr[i].fecha);
        if (fechaTrans >= fechaIni && fechaTrans <= fechaFinNum) {
            filtradas[j++] = arr[i];
        }
    }
    delete[] arr;

    // Ordenar por nombre de emisor
    for (int i = 0; i < contador - 1; i++) {
        for (int k = 0; k < contador - i - 1; k++) {
            if (strcmp(filtradas[k].nombreEmisor, filtradas[k+1].nombreEmisor) > 0) {
                swap(filtradas[k], filtradas[k+1]);
            } else if (strcmp(filtradas[k].nombreEmisor, filtradas[k+1].nombreEmisor) == 0) {
                if (filtradas[k].codOperacion > filtradas[k+1].codOperacion) {
                    swap(filtradas[k], filtradas[k+1]);
                }
            }
        }
    }

    // Mostrar reporte con formato de tabla mejorado
    cout << "\n|------------|-----------------------|-----------------------|------------|----------------|------------|\n";
    cout << "| Codigo     | Emisor                | Receptor              | Monto (Bs) | Banco          | Fecha      |\n";
    cout << "|------------|-----------------------|-----------------------|------------|----------------|------------|\n";
    
    float totalMonto = 0.0;
    for (int i = 0; i < contador; i++) {
        TransaccionReporte &t = filtradas[i];
        DGbanco* banco = buscarBanco(listaBancos, t.bancoReceptor);
         const char* nombreBanco = banco ? banco->descripcion : "Desconocido";
        
        printf("| %-10d | %-21s | %-21s | %10.2f | %-14s | %-10s |\n",
               t.codOperacion,
               truncarTexto(t.nombreEmisor, 21),
               truncarTexto(t.nombreReceptor, 21),
               t.monto,
               truncarTexto(nombreBanco, 14),
               t.fecha);
        totalMonto += t.monto;
    }
    
    cout << "|------------|-----------------------|-----------------------|------------|----------------|------------|\n";
    printf("| %-66s %15.2f |\n", "Total transacciones:", totalMonto);
    cout << "|------------------------------------------------------------------------------------------------------|\n";

    delete[] filtradas;
}

void mostrarReporteGeneralOrdenadoPorReceptor(DGper* listaPersonas, DGbanco* listaBancos,  char* fechaInicio,  char* fechaFin) {
    int totalTrans;
    TransaccionReporte* arr = recolectarTransaccionesEnvio(listaPersonas, totalTrans);
    if (!arr || totalTrans == 0) {
        cout << "No hay transacciones." << "\n";
        return;
    }

    int fechaIni = convertirFechaANumero(fechaInicio);
    int fechaFinNum = convertirFechaANumero(fechaFin);
    int contador = 0;

    for (int i = 0; i < totalTrans; i++) {
        int fechaTrans = convertirFechaANumero(arr[i].fecha);
        if (fechaTrans >= fechaIni && fechaTrans <= fechaFinNum) {
            contador++;
        }
    }

    if (contador == 0) {
        cout << "No hay transacciones en el rango especificado." << "\n";
        delete[] arr;
        return;
    }

    TransaccionReporte* filtradas = new TransaccionReporte[contador];
    int j = 0;
    for (int i = 0; i < totalTrans; i++) {
        int fechaTrans = convertirFechaANumero(arr[i].fecha);
        if (fechaTrans >= fechaIni && fechaTrans <= fechaFinNum) {
            filtradas[j++] = arr[i];
        }
    }
    delete[] arr;

    // Ordenar por nombre de receptor
    for (int i = 0; i < contador - 1; i++) {
        for (int k = 0; k < contador - i - 1; k++) {
            if (strcmp(filtradas[k].nombreReceptor, filtradas[k+1].nombreReceptor) > 0) {
                swap(filtradas[k], filtradas[k+1]);
            } else if (strcmp(filtradas[k].nombreReceptor, filtradas[k+1].nombreReceptor) == 0) {
                if (convertirFechaANumero(filtradas[k].fecha) > convertirFechaANumero(filtradas[k+1].fecha)) {
                    swap(filtradas[k], filtradas[k+1]);
                }
            }
        }
    }

    // Mostrar reporte con formato de tabla mejorado
    cout << "\n|------------|-----------------------|-----------------------|------------|----------------|------------|\n";
    cout << "| Codigo     | Emisor                | Receptor              | Monto (Bs) | Banco          | Fecha      |\n";
    cout << "|------------|-----------------------|-----------------------|------------|----------------|------------|\n";
    
    float totalMonto = 0.0;
    for (int i = 0; i < contador; i++) {
        TransaccionReporte &t = filtradas[i];
        DGbanco* banco = buscarBanco(listaBancos, t.bancoReceptor);
         const char* nombreBanco = banco ? banco->descripcion : "Desconocido";
        
        printf("| %-10d | %-21s | %-21s | %10.2f | %-14s | %-10s |\n",
               t.codOperacion,
               truncarTexto(t.nombreEmisor, 21),
               truncarTexto(t.nombreReceptor, 21),
               t.monto,
               truncarTexto(nombreBanco, 14),
               t.fecha);
        totalMonto += t.monto;
    }
    
    cout << "|------------|-----------------------|-----------------------|------------|----------------|------------|\n";
    printf("| %-66s %15.2f |\n", "Total transacciones:", totalMonto);
    cout << "|------------------------------------------------------------------------------------------------------|\n";

    delete[] filtradas;
}

void mostrarReporteEnviosBancoMercancial(DGper* listaPersonas, DGbanco* listaBancos) {
    int totalTrans;
    TransaccionReporte* arr = recolectarTransaccionesEnvio(listaPersonas, totalTrans);
    if (!arr || totalTrans == 0) {
        cout << "No hay transacciones." << "\n";
        return;
    }

    // Filtrar transacciones de banco Mercancial (codigo 1)
    int contador = 0;
    for (int i = 0; i < totalTrans; i++) {
        if (arr[i].bancoReceptor == 1) {
            contador++;
        }
    }

    if (contador == 0) {
        cout << "No hay transacciones para el banco Mercancial." << "\n";
        delete[] arr;
        return;
    }

    TransaccionReporte* filtradas = new TransaccionReporte[contador];
    int j = 0;
    for (int i = 0; i < totalTrans; i++) {
        if (arr[i].bancoReceptor == 1) {
            filtradas[j++] = arr[i];
        }
    }
    delete[] arr;

    // Ordenar por codigo de operacion
    for (int i = 0; i < contador - 1; i++) {
        for (int k = 0; k < contador - i - 1; k++) {
            if (filtradas[k].codOperacion > filtradas[k+1].codOperacion) {
                swap(filtradas[k], filtradas[k+1]);
            }
        }
    }

    // Mostrar reporte con formato de tabla mejorado
    cout << "\n|------------|-----------------------|-----------------------|------------|------------|\n";
    cout << "| Codigo     | Emisor                | Receptor              | Monto (Bs) | Fecha      |\n";
    cout << "|------------|-----------------------|-----------------------|------------|------------|\n";
    
    float totalMonto = 0.0;
    for (int i = 0; i < contador; i++) {
        TransaccionReporte &t = filtradas[i];
        printf("| %-10d | %-21s | %-21s | %10.2f | %-10s |\n",
               t.codOperacion,
               truncarTexto(t.nombreEmisor, 21),
               truncarTexto(t.nombreReceptor, 21),
               t.monto,
               t.fecha);
        totalMonto += t.monto;
    }
    
    cout << "|------------|-----------------------|-----------------------|------------|------------|\n";
    printf("| %-53s %15.2f |\n", "Total transacciones:", totalMonto);
    cout << "|--------------------------------------------------------------------------------------|\n";

    delete[] filtradas;
}

void mostrarReporteRecepcionesBanco(DGper* listaPersonas, DGbanco* listaBancos, int orden) {
    int codBanco = obtenerEnteroValido("Ingrese codigo del banco: ");
    DGbanco* banco = buscarBanco(listaBancos, codBanco);
    if (!banco) {
        cout << "Banco no encontrado." << "\n";
        return;
    }

    int totalTrans;
    TransaccionReporte* arr = recolectarTransaccionesEnvio(listaPersonas, totalTrans);
    if (!arr || totalTrans == 0) {
        cout << "No hay transacciones." << "\n";
        return;
    }

    // Filtrar recepciones para el banco
    int contador = 0;
    for (int i = 0; i < totalTrans; i++) {
        if (arr[i].bancoReceptor == codBanco) {
            contador++;
        }
    }

    if (contador == 0) {
        cout << "No hay recepciones para este banco." << "\n";
        delete[] arr;
        return;
    }

    TransaccionReporte* filtradas = new TransaccionReporte[contador];
    int j = 0;
    for (int i = 0; i < totalTrans; i++) {
        if (arr[i].bancoReceptor == codBanco) {
            filtradas[j++] = arr[i];
        }
    }
    delete[] arr;

    // Ordenar segun criterio
    if (orden == 1) { // Por fecha
        for (int i = 0; i < contador - 1; i++) {
            for (int k = 0; k < contador - i - 1; k++) {
                int fecha1 = convertirFechaANumero(filtradas[k].fecha);
                int fecha2 = convertirFechaANumero(filtradas[k+1].fecha);
                if (fecha1 > fecha2) {
                    swap(filtradas[k], filtradas[k+1]);
                }
            }
        }
    } else { // Por codigo de operacion
        for (int i = 0; i < contador - 1; i++) {
            for (int k = 0; k < contador - i - 1; k++) {
                if (filtradas[k].codOperacion > filtradas[k+1].codOperacion) {
                    swap(filtradas[k], filtradas[k+1]);
                }
            }
        }
    }

    // Mostrar reporte con formato de tabla mejorado
    cout << "\n|------------|-----------------------|-----------------------|------------|------------|\n";
    cout << "| Codigo     | Emisor                | Receptor              | Monto (Bs) | Fecha      |\n";
    cout << "|------------|-----------------------|-----------------------|------------|------------|\n";
    
    float totalMonto = 0.0;
    for (int i = 0; i < contador; i++) {
        TransaccionReporte &t = filtradas[i];
        printf("| %-10d | %-21s | %-21s | %10.2f | %-10s |\n",
               t.codOperacion,
               truncarTexto(t.nombreEmisor, 21),
               truncarTexto(t.nombreReceptor, 21),
               t.monto,
               t.fecha);
        totalMonto += t.monto;
    }
    
    cout << "|------------|-----------------------|-----------------------|------------|------------|\n";
    printf("| %-53s %15.2f |\n", "Total recepciones:", totalMonto);
    cout << "|--------------------------------------------------------------------------------------|\n";

    delete[] filtradas;
}

void mostrarReporteRecepcionesCliente(DGper* listaPersonas, DGbanco* listaBancos) {
    int cedula = obtenerEnteroValido("Ingrese cedula del cliente: ");
    DGper* cliente = NULL;
    DGper* temp = listaPersonas;
    while (temp) {
        if (temp->cedula == cedula) {
            cliente = temp;
            break;
        }
        temp = temp->prox;
    }
    if (!cliente) {
        cout << "Cliente no encontrado." << "\n";
        return;
    }

    // Mostrar encabezado
    cout << "\n|-----------------------|------------|-----------------------|----------------|------------|\n";
    cout << "| Cliente               | Cedula     | Recepciones de         | Monto total    | Cantidad   |\n";
    cout << "|-----------------------|------------|-----------------------|----------------|------------|\n";
    
    // Contar recepciones y calcular monto total
    float totalMonto = 0.0;
    int contador = 0;
    DGtransac* trans = cliente->ptran;
    while (trans != NULL) {
        if (trans->direccion == 0) { // Recepcion
            contador++;
            totalMonto += trans->monto;
        }
        trans = trans->ptraprox;
    }
    
    printf("| %-21s | %-10d | %-21s | %14.2f | %-10d |\n",
           truncarTexto(cliente->nombre, 21),
           cliente->cedula,
           "Todos los bancos",
           totalMonto,
           contador);
    cout << "|-----------------------|------------|-----------------------|----------------|------------|\n";

    // Mostrar tabla de transacciones si hay datos
    if (contador > 0) {
        cout << "\n|------------|-----------------------|------------|----------------|------------|\n";
        cout << "| Codigo     | Emisor                | Monto (Bs) | Banco          | Fecha      |\n";
        cout << "|------------|-----------------------|------------|----------------|------------|\n";
        
        trans = cliente->ptran;
        while (trans != NULL) {
            if (trans->direccion == 0) {
                DGbanco* banco = buscarBanco(listaBancos, trans->bancoReceptor);
                 const char* nombreBanco = banco ? banco->descripcion : "Desconocido";
                
                // Buscar nombre del emisor
                char nombreEmisor[31] = "Desconocido";
                DGper* emisor = listaPersonas;
                while (emisor != NULL) {
                    if (emisor->cedula == trans->cedula) {
                        strcpy(nombreEmisor, emisor->nombre);
                        break;
                    }
                    emisor = emisor->prox;
                }
                
                printf("| %-10d | %-21s | %10.2f | %-14s | %-10s |\n",
                       trans->codOperacion,
                       truncarTexto(nombreEmisor, 21),
                       trans->monto,
                       truncarTexto(nombreBanco, 14),
                       trans->fecha);
            }
            trans = trans->ptraprox;
        }
        
        cout << "|------------|-----------------------|------------|----------------|------------|\n";
    }
    
    printf("| %-53s %15.2f |\n", "Total recepciones:", totalMonto);
    cout << "|--------------------------------------------------------------------------------------|\n";
}

void mostrarReporteEnviosCliente(DGper* listaPersonas, DGbanco* listaBancos) {
    int cedula = obtenerEnteroValido("Ingrese cedula del cliente: ");
    DGper* cliente = NULL;
    DGper* temp = listaPersonas;
    while (temp) {
        if (temp->cedula == cedula) {
            cliente = temp;
            break;
        }
        temp = temp->prox;
    }
    if (!cliente) {
        cout << "Cliente no encontrado." << "\n";
        return;
    }

    // Mostrar encabezado
    cout << "\n|-----------------------|------------|-----------------------|----------------|------------|\n";
    cout << "| Cliente               | Cedula     | Envios a              | Monto total    | Cantidad   |\n";
    cout << "|-----------------------|------------|-----------------------|----------------|------------|\n";
    
    // Contar envios y calcular monto total
    float totalMonto = 0.0;
    int contador = 0;
    DGtransac* trans = cliente->ptran;
    while (trans != NULL) {
        if (trans->direccion == 1) { // Envio
            contador++;
            totalMonto += trans->monto;
        }
        trans = trans->ptraprox;
    }
    
    printf("| %-21s | %-10d | %-21s | %14.2f | %-10d |\n",
           truncarTexto(cliente->nombre, 21),
           cliente->cedula,
           "Todos los bancos",
           totalMonto,
           contador);
    cout << "|-----------------------|------------|-----------------------|----------------|------------|\n";

    // Mostrar tabla de transacciones si hay datos
    if (contador > 0) {
        cout << "\n|----------------|------------|-----------------------|------------|------------|\n";
        cout << "| Banco          | Codigo     | Receptor              | Monto (Bs) | Fecha      |\n";
        cout << "|----------------|------------|-----------------------|------------|------------|\n";
        
        trans = cliente->ptran;
        while (trans != NULL) {
            if (trans->direccion == 1) {
                DGbanco* banco = buscarBanco(listaBancos, trans->bancoReceptor);
                 const char* nombreBanco = banco ? banco->descripcion : "Desconocido";
                
                // Buscar nombre del receptor
                char nombreReceptor[31] = "Desconocido";
                DGper* receptor = listaPersonas;
                while (receptor != NULL) {
                    if (receptor->cedula == trans->cedula) {
                        strcpy(nombreReceptor, receptor->nombre);
                        break;
                    }
                    receptor = receptor->prox;
                }
                
                printf("| %-14s | %-10d | %-21s | %10.2f | %-10s |\n",
                       truncarTexto(nombreBanco, 14),
                       trans->codOperacion,
                       truncarTexto(nombreReceptor, 21),
                       trans->monto,
                       trans->fecha);
            }
            trans = trans->ptraprox;
        }
        
        cout << "|----------------|------------|-----------------------|------------|------------|\n";
    }
    
    printf("| %-53s %15.2f |\n", "Total envios:", totalMonto);
    cout << "|--------------------------------------------------------------------------------------|\n";
}

void mostrarReporteRecepcionesBancoPersona(DGper* listaPersonas) {
    // Crear lista de totales
    TotalRecepcion* listaTotales = NULL;
    
    // Recorrer todas las personas
    DGper* persona = listaPersonas;
    while (persona != NULL) {
        // Recorrer transacciones de cada persona
        DGtransac* trans = persona->ptran;
        while (trans != NULL) {
            if (trans->direccion == 0) { // Recepcion
                // Buscar si ya existe un registro para este banco y persona
                TotalRecepcion* actual = listaTotales;
                TotalRecepcion* anterior = NULL;
                
                while (actual) {
                    if (actual->banco == trans->bancoReceptor && actual->cedula == persona->cedula) {
                        actual->total += trans->monto;
                        break;
                    }
                    anterior = actual;
                    actual = actual->next;
                }
                
                if (!actual) {
                    TotalRecepcion* nuevo = new TotalRecepcion;
                    nuevo->banco = trans->bancoReceptor;
                    nuevo->cedula = persona->cedula;
                    nuevo->total = trans->monto;
                    nuevo->next = listaTotales;
                    listaTotales = nuevo;
                }
            }
            trans = trans->ptraprox;
        }
        persona = persona->prox;
    }

    if (!listaTotales) {
        cout << "No hay recepciones registradas." << "\n";
        return;
    }

    // Ordenar por banco
    bool ordenado = false;
    while (!ordenado) {
        ordenado = true;
        TotalRecepcion** ptr = &listaTotales;
        while (*ptr && (*ptr)->next) {
            TotalRecepcion* a = *ptr;
            TotalRecepcion* b = a->next;
            
            if (a->banco > b->banco) {
                a->next = b->next;
                b->next = a;
                *ptr = b;
                ordenado = false;
            }
            ptr = &(*ptr)->next;
        }
    }

    // Mostrar reporte con formato de tabla mejorado
    cout << "\n|-------|------------|-----------------------|------------|\n";
    cout << "| Banco | Cedula     | Nombre                | Total (Bs) |\n";
    cout << "|-------|------------|-----------------------|------------|\n";
    
    float granTotal = 0.0;
    int currentBanco = -1;
    TotalRecepcion* temp = listaTotales;
    
    while (temp) {
        if (temp->banco != currentBanco) {
            currentBanco = temp->banco;
            cout << "|-------|------------|-----------------------|------------|\n";
        }
        
        // Buscar nombre de la persona
        char nombre[31] = "Desconocido";
        DGper* per = listaPersonas;
        while (per) {
            if (per->cedula == temp->cedula) {
                strcpy(nombre, per->nombre);
                break;
            }
            per = per->prox;
        }
        
        printf("| %-5d | %-10d | %-21s | %10.2f |\n",
               temp->banco,
               temp->cedula,
               truncarTexto(nombre, 21),
               temp->total);
        granTotal += temp->total;
        
        temp = temp->next;
    }
    
    cout << "|-------|------------|-----------------------|------------|\n";
    printf("| %-41s %15.2f |\n", "Gran total:", granTotal);
    cout << "|---------------------------------------------------------|\n";
    
    // Liberar memoria
    while (listaTotales) {
        TotalRecepcion* temp = listaTotales;
        listaTotales = listaTotales->next;
        delete temp;
    }
}

void mostrarReporteRecepcionesPersonaBanco(DGper* listaPersonas) {
    // Crear lista de totales
    TotalRecepcion* listaTotales = NULL;
    
    // Recorrer todas las personas
    DGper* persona = listaPersonas;
    while (persona != NULL) {
        // Recorrer transacciones de cada persona
        DGtransac* trans = persona->ptran;
        while (trans != NULL) {
            if (trans->direccion == 0) { // Recepcion
                // Buscar si ya existe un registro para esta persona y banco
                TotalRecepcion* actual = listaTotales;
                TotalRecepcion* anterior = NULL;
                
                while (actual) {
                    if (actual->cedula == persona->cedula && actual->banco == trans->bancoReceptor) {
                        actual->total += trans->monto;
                        break;
                    }
                    anterior = actual;
                    actual = actual->next;
                }
                
                if (!actual) {
                    TotalRecepcion* nuevo = new TotalRecepcion;
                    nuevo->cedula = persona->cedula;
                    nuevo->banco = trans->bancoReceptor;
                    nuevo->total = trans->monto;
                    nuevo->next = listaTotales;
                    listaTotales = nuevo;
                }
            }
            trans = trans->ptraprox;
        }
        persona = persona->prox;
    }

    if (!listaTotales) {
        cout << "No hay recepciones registradas." << "\n";
        return;
    }

    // Ordenar por cedula
    bool ordenado = false;
    while (!ordenado) {
        ordenado = true;
        TotalRecepcion** ptr = &listaTotales;
        while (*ptr && (*ptr)->next) {
            TotalRecepcion* a = *ptr;
            TotalRecepcion* b = a->next;
            
            if (a->cedula > b->cedula) {
                a->next = b->next;
                b->next = a;
                *ptr = b;
                ordenado = false;
            }
            ptr = &(*ptr)->next;
        }
    }

    // Mostrar reporte con formato de tabla mejorado
    cout << "\n|------------|-----------------------|-------|------------|\n";
    cout << "| Cedula     | Nombre                | Banco | Total (Bs) |\n";
    cout << "|------------|-----------------------|-------|------------|\n";
    
    float granTotal = 0.0;
    int currentCedula = -1;
    TotalRecepcion* temp = listaTotales;
    
    while (temp) {
        if (temp->cedula != currentCedula) {
            currentCedula = temp->cedula;
            // Buscar nombre de la persona
            char nombre[31] = "Desconocido";
            DGper* per = listaPersonas;
            while (per) {
                if (per->cedula == currentCedula) {
                    strcpy(nombre, per->nombre);
                    break;
                }
                per = per->prox;
            }
            cout << "|------------|-----------------------|-------|------------|\n";
            printf("| %-10d | %-21s |       |            |\n", currentCedula, truncarTexto(nombre, 21));
        }
        
        printf("|            |                       | %-5d | %10.2f |\n",
               temp->banco,
               temp->total);
        granTotal += temp->total;
        
        temp = temp->next;
    }
    
    cout << "|------------|-----------------------|-------|------------|\n";
    printf("| %-41s %15.2f |\n", "Gran total:", granTotal);
    cout << "|---------------------------------------------------------|\n";
    
    // Liberar memoria
    while (listaTotales) {
        TotalRecepcion* temp = listaTotales;
        listaTotales = listaTotales->next;
        delete temp;
    }
}

// Modificacion de la funcion mostrarReportes
void mostrarReportes(DGper* listaPersonas, DGbanco* listaBancos) {
    int op = -1;
    while (op != 0) {
        cout << "\n-------------------------------------------\n";
        cout << "\tSISTEMA DIGIPAGO MERCANCIAL\n";
        cout << "-------------------------------------------\n";
        cout << "\t\t3. REPORTES\n";
        cout << "-------------------------------------------\n";
        cout << "1. GENERAL: Todas las transacciones entre dos fechas\n";
        cout << "2. POR BANCO\n";
        cout << "3. POR CLIENTE\n";
        cout << "4. MERCADEO\n";
        cout << "0. Salir\n";
        
        op = obtenerEnteroValido("Su opcion: ");
        
        switch (op) {
            case 1: {
                char fechaInicio[11], fechaFin[11];
                cout << "Fecha inicio (DD/MM/AAAA): ";
                obtenerLineaTexto(fechaInicio, 11);
                cout << "Fecha fin (DD/MM/AAAA): ";
                obtenerLineaTexto(fechaFin, 11);
                
                cout << "1. Ordenado por fecha\n";
                cout << "2. Ordenado por nombre de emisor\n";
                cout << "3. Ordenado por nombre de receptor\n";
                
                int subop = obtenerEnteroValido("Su opcion: ");
                switch (subop) {
                    case 1:
                        mostrarReporteGeneralOrdenadoPorFecha(listaPersonas, listaBancos, fechaInicio, fechaFin);
                        break;
                    case 2:
                        mostrarReporteGeneralOrdenadoPorEmisor(listaPersonas, listaBancos, fechaInicio, fechaFin);
                        break;
                    case 3:
                        mostrarReporteGeneralOrdenadoPorReceptor(listaPersonas, listaBancos, fechaInicio, fechaFin);
                        break;
                    default:
                        cout << "Opcion invalida\n";
                }
                break;
            }
            case 2: {
                cout << "1. Envios de banco Mercancial (sort: cod-oper)\n";
                cout << "2. Recepciones de un banco (sort: fecha)\n";
                cout << "3. Recepciones de un banco (sort: codigo de operacion)\n";
                
                int subop = obtenerEnteroValido("Su opcion: ");
                switch (subop) {
                    case 1:
                        mostrarReporteEnviosBancoMercancial(listaPersonas, listaBancos);
                        system("pause");
                        system("cls");
                        break;
                    case 2:
                    case 3:
                        mostrarReporteRecepcionesBanco(listaPersonas, listaBancos, subop);
                        system("pause");
                        system("cls");
                        break;
                    default:
                        cout << "Opcion invalida\n";
                }   
                break;
            }
            case 3: {
                cout << "1. Todas las transacciones recibidas (sort: fecha)\n";
                cout << "2. Todas las transacciones emitidas (sort: banco destino)\n";
                
                int subop = obtenerEnteroValido("Su opcion: ");
                switch (subop) {
                    case 1:
                        mostrarReporteRecepcionesCliente(listaPersonas, listaBancos);
                        system("pause");
                        system("cls");
                        break;
                    case 2:
                        mostrarReporteEnviosCliente(listaPersonas, listaBancos);
                        system("pause");
                        system("cls");
                        break;
                    default:
                        cout << "Opcion invalida\n";
                }
                break;
            }
            case 4: {
                cout << "1. Totales recepciones por banco/persona (sort: banco)\n";
                cout << "2. Totales recepciones persona/banco (sort: persona)\n";
                
                int subop = obtenerEnteroValido("Su opcion: ");
                switch (subop) {
                    case 1:
                        mostrarReporteRecepcionesBancoPersona(listaPersonas);
                        system("pause");
                        system("cls");
                        break;
                    case 2:
                        mostrarReporteRecepcionesPersonaBanco(listaPersonas);
                        system("pause");
                        system("cls");
                        break;
                    default:
                        cout << "Opcion invalida\n";
                }
                break;
            }
            
        }
        
        if (op != 0) {
            cout << "\nPresione cualquier tecla para continuar...";
            getchar();
            getchar(); // Para capturar el enter
        }
    }
}

void Mantemimiento(DGper **Per, DGbanco **Ban, int n){
    int op=-1;
    while (op!=0){
        cout << "\n\n-------------------------------------------\n";
        cout << "\n\tSISTEMA DIGIPAGO MERCANCIAL\n";
        cout << "\n-------------------------------------------\n";
        cout << "\n\t\t"<<n<<". MANTENIMIENTO\n";
        cout << "\n-------------------------------------------\n";
        cout << "\n\t\t\tPERSONAS\n";
        cout << "1. AGREGAR \n";
        cout << "2. MODIFICAR telefono \n";
        cout << "3. ELIMINAR \n";
        cout << "4. BANCOS asociados\n";
        cout << "5. CONSULTAR por cedula\n";
        cout << "6. CONSULTAR por nombre\n";
        cout << "7. Mostrar todas las personas\n";
        cout << "\n\n\tBANCOS ALIADOS\n";
        cout << "8. Entidades afiliadas a DIGIPAGO\n";
        cout << "\n\t\tTRANSACCIONES\n";
        cout << "9. Gestionar transacciones\n";
        cout << "\n\t\t";
        cout << "\n0. Salir\n";
        fflush(stdin);
        op = obtenerEnteroValido("\nSu opcion: ");
        system("cls");
        switch (op){
            case 1: {
                cout << "\n-------------------------------------------\n";
                cout << "\n\tSISTEMA DIGIPAGO MERCANCIAL\n";
                cout << "\n-------------------------------------------\n";
                cout << "\n\t\t"<<n<<"."<<op<<" MANTENIMIENTO\n"; 
                cout << "\n-------------------------------------------\n";
                char continuar = 's';             
                while (continuar == 's' || continuar == 'S') {
                    int cedulaIngresada;
                    char nombreIngresado[31];
                    char telefonoIngresado[11];
                    char confirmacion;
                    
                    // Verificar cedula primero
                    cedulaIngresada = obtenerEnteroValido("Ingrese la cedula (0 para cancelar): ");
                    if (cedulaIngresada == 0) {
                        continuar = 'n';
                        continue;
                    }
                    
                    if (cedulaExiste(*Per, cedulaIngresada)) {
                        cout << "Error: La cedula ya existe. No se puede agregar." << "\n";
                        cout << "\n<Pulse cualquier tecla para continuar>";
                        getchar();
                        continue;
                    }
                    
                    cout << "Ingrese el nombre: ";
                    obtenerLineaTexto(nombreIngresado, 31);

                    cout << "Ingrese el telefono : ";
                    obtenerLineaTexto(telefonoIngresado, 12);

                    cout << "¿Desea agregar la informacion (S/N)? ";
                    cin >> confirmacion;
                    clearInputBuffer();

                    if (confirmacion == 'S' || confirmacion == 's') {
                        agregarPersona(Per, *Ban, cedulaIngresada, nombreIngresado, telefonoIngresado);
                    } else {
                        cout << "La persona no ha sido agregada." << "\n";
                    }
                    cout << "¿Desea agregar otra persona? (s/n): ";
                    cin >> continuar;
                    clearInputBuffer();
                }
                guardarArchivoPersonas("listaPersonas.txt", *Per);
                
            } 
            break;
            case 2: {
                cout << "\n-------------------------------------------\n";
                cout << "\n\tSISTEMA DIGIPAGO MERCANCIAL\n";
                cout << "\n-------------------------------------------\n";
                cout << "\n\t\t" << n << "." << op << " MANTENIMIENTO\n";
                cout << "\n-------------------------------------------\n";
                modificarTelefonoPersona(Per);
                guardarArchivoPersonas("listaPersonas.txt", *Per);
            };break;
            case 3:{
                cout << "\n-------------------------------------------\n";
                cout << "\n\tSISTEMA DIGIPAGO MERCANCIAL\n";
                cout << "\n-------------------------------------------\n";
                cout << "\n\t\t" << n << "." << op << " MANTENIMIENTO\n";
                cout << "\n-------------------------------------------\n";
                eliminarPersona(Per);
                guardarArchivoPersonas("listaPersonas.txt", *Per);
            }
            break;
           case 4: {
                cout << "\n-------------------------------------------\n";
                cout << "\n\tSISTEMA DIGIPAGO MERCANCIAL\n";
                cout << "\n-------------------------------------------\n";
                cout << "\n\t\t" << n << "." << op << " MANTENIMIENTO\n";
                cout << "\n-------------------------------------------\n";

                int cedulaConsulta;
                DGper* cliente = NULL;
                DGper* buscador = *Per;

                cedulaConsulta = obtenerEnteroValido("Indique cedula de identidad: ");

                while (buscador != NULL) {
                    if (buscador->cedula == cedulaConsulta) {
                        cliente = buscador;
                        break;
                    }
                    buscador = buscador->prox;
                }

                if (cliente) {
                    cout << "Nombre: " << cliente->nombre << "\n";
                    cout << "Telefono actual: " << cliente->telefono << "\n";

                    cout << "\nBancos afiliados a este cliente:\n";
                    DGbanco* bancoAfiliadoActual = cliente->banco;
                    int contadorB = 1;
                    while (bancoAfiliadoActual != NULL) {
                        cout << contadorB++ << ". " << bancoAfiliadoActual->descripcion << " (" << bancoAfiliadoActual->codbanco << ")" << "\n";
                        bancoAfiliadoActual = bancoAfiliadoActual->prox;
                    }
                    if (contadorB == 1) {
                        cout << "El cliente no tiene bancos asociados." << "\n";
                    }

                    cout << "\nOpciones de bancos que pueden asociarse en el sistema:\n";
                    DGbanco* bancoSistema = *Ban;
                    while (bancoSistema != NULL) {
                        cout << bancoSistema->descripcion << " (" << bancoSistema->codbanco << ")  ";
                        bancoSistema = bancoSistema->prox;
                    }
                    cout << "\n-----------------------------" << "\n";

                    char opcion;
                    cout << "Su opcion (A=Agregar, E=Eliminar, 0=Volver): ";
                    cin >> opcion;
                    clearInputBuffer();
                    

                    while (opcion != '0' && (opcion == 'A' || opcion == 'a' || opcion == 'E' || opcion == 'e')) {
                        int codigoBancoOp;
                        cout << "Codigo: ";
                        cin >> codigoBancoOp;
                        clearInputBuffer();

                        DGbanco* bancoEnSistema = buscarBanco(*Ban, codigoBancoOp);
                        if (bancoEnSistema) {
                            if (opcion == 'A' || opcion == 'a') {
                                agregarBancoCliente(cliente, bancoEnSistema);
                            } else if (opcion == 'E' || opcion == 'e') {
                                eliminarBancoCliente(cliente, codigoBancoOp);
                            }
                        } else {
                            cout << "Opcion invalida: Codigo de banco " << codigoBancoOp << " no encontrado en el sistema." << "\n";
                            cout << "<Pulse cualquier tecla para continuar>" << "\n";
                            getchar();
                        }
                        cout << "\nSu opcion (A=Agregar, E=Eliminar, 0=Volver): ";
                        cin >> opcion;
                        clearInputBuffer();
                    }

                } else {
                    cout << "\nNo se encontro ninguna persona con la cedula " << cedulaConsulta << "." << "\n";
                }

                cout << "\n<Pulse cualquier tecla para volver al menu anterior>";
                getchar();
                guardarArchivoPersonas("listaPersonas.txt", *Per);
                getchar();
            }
            break;
           case 5: {
            cout << "\n-------------------------------------------\n";
            cout << "\n\tSISTEMA DIGIPAGO MERCANCIAL\n";
            cout << "\n-------------------------------------------\n";
            cout << "\n\t\t" << n << "." << op << " MANTENIMIENTO\n";
            cout << "\n-------------------------------------------\n";

            int cedulaConsulta;
            DGper* clienteEncontrado = NULL;
            DGper* buscador = *Per;

            cedulaConsulta=obtenerEnteroValido("Indique cedula de identidad a consultar: ");

            while (buscador != NULL) {
                if (buscador->cedula == cedulaConsulta) {
                    clienteEncontrado = buscador;
                    break;
                }
                buscador = buscador->prox;
            }

            if (clienteEncontrado) {
                cout << "\nDatos del cliente encontrado:\n";
                cout << "Cedula: " << clienteEncontrado->cedula << "\n";
                cout << "Nombre: " << clienteEncontrado->nombre << "\n";
                cout << "Telefono actual: " << clienteEncontrado->telefono << "\n";

                cout << "\nBancos afiliados a este cliente:\n";
                DGbanco* bancoAfiliadoActual = clienteEncontrado->banco;
                int contadorB = 1;
                while (bancoAfiliadoActual != NULL) {
                    cout << contadorB++ << ". " << bancoAfiliadoActual->descripcion << " (" << bancoAfiliadoActual->codbanco << ")" << "\n";
                    bancoAfiliadoActual = bancoAfiliadoActual->prox;
                }
                if (contadorB == 1) {
                    cout << "El cliente no tiene bancos asociados." << "\n";
                }

                // Mostrar transacciones
                mostrarTransaccionesPersona(clienteEncontrado);
            } else {
                cout << "\nNo se ubica dicha cedula." << "\n";
            }

            cout << "\n<Pulse cualquier tecla para volver al menu anterior>";
            getchar();
        }
           break;
            case 6:{
                cout << "\n-------------------------------------------\n";
                cout << "\n\tSISTEMA DIGIPAGO MERCANCIAL\n";
                cout << "\n-------------------------------------------\n";
                cout << "\n\t\t" << n << "." << op << " MANTENIMIENTO\n";
                cout << "\n-------------------------------------------\n";

                char nombreBusqueda[31];
                DGper* buscador = *Per;
                bool encontrado = false;

                cout << "Ingrese el nombre a buscar: ";
                obtenerLineaTexto(nombreBusqueda, 31);

                cout << "\nResultados de la busqueda por nombre '" << nombreBusqueda << "':\n";
                cout << "-----------------------------------------------------\n";

                while (buscador != NULL) {
                    if (strcmp(buscador->nombre, nombreBusqueda) == 0) {
                        cout << "Cedula: " << buscador->cedula << "\n";
                        cout << "Nombre: " << buscador->nombre << "\n";
                        cout << "Telefono: " << buscador->telefono << "\n";
                        cout << "-----------------------------------------------------\n";
                        encontrado = true;
                    }
                    buscador = buscador->prox;
                }

                if (!encontrado) {
                    cout << "No se encontraron clientes con el nombre '" << nombreBusqueda << "'." << "\n";
                    cout << "-----------------------------------------------------\n";
                }

                cout << "\n<Pulse cualquier tecla para volver al menu anterior>";
                getchar();
            }
            break;
            case 7:
                cout << "\n-------------------------------------------\n";
                cout << "\n\tSISTEMA DIGIPAGO MERCANCIAL\n";
                cout << "\n-------------------------------------------\n";
                cout << "\n\t\t"<<n<<"."<<op<<" MANTENIMIENTO\n";
                cout << "\n-------------------------------------------\n";
                 ListaPer(*Per);
                 getchar();
                break;
            case 8: {
                cout << "\n-------------------------------------------\n";
                cout << "\n\tSISTEMA DIGIPAGO MERCANCIAL\n";
                cout << "\n-------------------------------------------\n";
                cout << "\n\t\t"<<n<<"."<<op<<" MANTENIMIENTO\n";
                cout << "\n\t\t\tBANCOS ALIADOS\n";
                cout << "\n-------------------------------------------\n";

                cout << "Bancos existentes:\n";
                DGbanco* bancoExistente = *Ban;
                while (bancoExistente != NULL) {
                    cout << "Codigo: " << bancoExistente->codbanco << ", Descripcion: " << bancoExistente->descripcion << "\n";
                    bancoExistente = bancoExistente->prox;
                }
                cout << "-------------------------------------------\n";

                cout << "Opciones: A (Agregar), E (Eliminar), 0 (Volver)\n";
                char opcionBanco;
                cout << "Seleccione una opcion: ";
                cin >> opcionBanco;
                clearInputBuffer();

                if (opcionBanco == 'A' || opcionBanco == 'a') {
                    int nuevoCodigo;
                    char nuevaDescripcion[11];

                    cout << "Ingrese el codigo del nuevo banco: ";
                    cin >> nuevoCodigo;
                    clearInputBuffer();

                    if (buscarBanco(*Ban, nuevoCodigo) != NULL) {
                        cout << "Error: El codigo de banco " << nuevoCodigo << " ya existe." << "\n";
                    } else {
                        cout << "Ingrese la descripcion del nuevo banco (max. 10 caracteres): ";
                        obtenerLineaTexto(nuevaDescripcion, 11);

                        DGbanco* nuevoBanco = new DGbanco;
                        nuevoBanco->codbanco = nuevoCodigo;
                        strcpy(nuevoBanco->descripcion, nuevaDescripcion);
                        nuevoBanco->prox = *Ban;
                        *Ban = nuevoBanco;
                        cout << "<Registro agregado exitosamente. Pulse cualquier tecla>";
                        getchar();
                    }
                } else if (opcionBanco == 'E' || opcionBanco == 'e') {
                    int codigoEliminar;
                    cout << "Ingrese el codigo del banco a eliminar: ";
                    cin >> codigoEliminar;
                    clearInputBuffer();

                    DGbanco* bancoAEliminar = buscarBanco(*Ban, codigoEliminar);

                    if (bancoAEliminar == NULL) {
                        cout << "Error: El codigo de banco " << codigoEliminar << " no existe." << "\n";
                    } else {
                        char confirmacion;
                        cout << "¿Esta seguro que desea eliminar el banco '" << bancoAEliminar->descripcion << "' (codigo " << codigoEliminar << ") y TODAS sus referencias en el sistema? (S/N): ";
                        cin >> confirmacion;
                        clearInputBuffer();

                        if (confirmacion == 'S' || confirmacion == 's') {
                            DGbanco* actualBanco = *Ban;
                            DGbanco* anteriorBanco = NULL;

                            while (actualBanco != NULL) {
                                if (actualBanco->codbanco == codigoEliminar) {
                                    if (anteriorBanco == NULL) {
                                        *Ban = actualBanco->prox;
                                    } else {
                                        anteriorBanco->prox = actualBanco->prox;
                                    }
                                    delete actualBanco;
                                    cout << "Banco con codigo " << codigoEliminar << " eliminado del sistema." << "\n";

                                    eliminarReferenciasBanco(Per, codigoEliminar);

                                    cout << "<Pulse cualquier tecla>";
                                    getchar();
                                    goto volver_menu_bancos; 
                                }
                                anteriorBanco = actualBanco;
                                actualBanco = actualBanco->prox;
                            }
                        } else {
                            cout << "Eliminacion cancelada. Pulse cualquier tecla>";
                            getchar();
                        }
                    }
                } else if (opcionBanco == '0') {
                } else {
                    cout << "Opcion invalida. Pulse cualquier tecla>";
                    getchar();
                }

                volver_menu_bancos:;
                guardarArchivoBancos("listaBancos.txt", *Ban);
            }
            break;
            case 9: {
                cout << "\n-------------------------------------------\n";
                cout << "\n\tSISTEMA DIGIPAGO MERCANCIAL\n";
                cout << "\n-------------------------------------------\n";
                cout << "\n\t\t" << n << "." << op << " TRANSACCIONES\n";
                cout << "\n-------------------------------------------\n";
                
                cout << "1. Consultar transaccion\n";
                cout << "2. Eliminar transaccion\n";
                cout << "0. Volver\n";
                
                int subopcion = obtenerEnteroValido("Su opcion: ");
                
                switch (subopcion) {
                    case 1: {
                        consultarTransaccion(*Per);
                        break;
                    }
                    case 2: {
                        eliminarTransaccion(Per);
                        guardarArchivoPersonas("listaPersonas.txt", *Per);
                        guardarTransacciones("transacciones.txt", *Per);
                        break;
                    }
                }
                break;
            }
        };
        system("cls");
    };
}

int main() {
    int op = -1; 
    DGbanco *Ban = NULL;
    DGper *Per = NULL;
    
    leerArchivoBancos("listaBancos.txt", &Ban);
    leerArchivoPersonas("listaPersonas.txt", Ban, &Per);
    leerTransacciones("transacciones.txt", &Per);
    
    while (op != 0) {
        cout << "\n\n-------------------------------------------\n";
        cout << "\tSISTEMA DIGIPAGO MERCANCIAL";
        cout << "\n-------------------------------------------\n";
        cout << "\t\tRealizado por\n";
        cout << "Zahed Chacour C.I. 30.729.959\n";
		cout << "Luis Alfaro  C.I. 31.784.382\n";
		cout << "Simon Yajure  C.I. 28.424.639 \n";
		cout << "Nicola Sigillo  C.I. 30.849.167\n";
        cout << "-------------------------------------------";
        cout << "\n\n\t\tMENU PRINCIPAL\n\n";
        cout << "1. MANTENIMIENTO \n";
        cout << "2. REALIZAR PAGO\n";
        cout << "3. REPORTES \n";
        cout << "\n0. Salir\n";
        
        op = obtenerEnteroValido("Su opcion: ");
        system("pause");
        system("cls");
        switch (op) {
            case 1: 
                Mantemimiento(&Per, &Ban, op);
                break;
            case 2:
                realizarPago(Per, Ban);
                break;
            case 3: 
                mostrarReportes(Per, Ban);  // Actualizado para pasar listaBancos
                break;
        }
        
        guardarArchivoBancos("listaBancos.txt", Ban);
        guardarArchivoPersonas("listaPersonas.txt", Per);
        guardarTransacciones("transacciones.txt", Per);
        
        system("cls");
    }
    
    return 0;
}

