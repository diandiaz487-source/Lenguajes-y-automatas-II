
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100 // Establece el tamaño máximo de las expresiones.

/* Determina la prioridad de un operador matemático a partir
   del carácter recibido. Devuelve 2 para multiplicación y división,
   1 para suma y resta, y 0 cuando no corresponde a un operador. */
int obtenerPrioridad(char caracter) {
    if (caracter == '*' || caracter == '/') return 2;
    if (caracter == '+' || caracter == '-') return 1;
    return 0;
}

/* Identifica si el carácter recibido corresponde a un operador
   matemático (+, -, * o /). Devuelve 1 si es un operador
   y 0 si es una letra, número u otro símbolo diferente. */
int identificarOperador(char caracter) {
    return caracter == '+' || caracter == '-' ||
           caracter == '*' || caracter == '/';
}

/* Inserta el carácter recibido en la pila, incrementando
   la posición del tope para almacenar el nuevo elemento.
   No devuelve ningún valor, ya que modifica directamente la pila. */
void insertarPila(char pila[], int *tope, char caracter) {
    pila[++(*tope)] = caracter;
}

/* Extrae el último carácter almacenado en la pila y disminuye
   la posición del tope. Devuelve el carácter que fue retirado. */
char extraerPila(char pila[], int *tope) {
    return pila[(*tope)--];
}

/* Elimina los espacios y saltos de línea de una cadena.
   Copia los caracteres válidos de la expresión original
   en una segunda cadena y agrega el carácter nulo al final.
   Modifica directamente la cadena destino. */
void eliminarEspacios(char *destino, char *origen) {
    int j = 0;

    for (int i = 0; origen[i]; i++) {
        if (origen[i] != ' ' && origen[i] != '\n')
            destino[j++] = origen[i];
    }

    destino[j] = '\0';
}

/* Realiza la conversión de una expresión infija a postfija.
   Recorre cada carácter, identifica operandos, operadores
   y paréntesis. Utiliza una pila para organizar los operadores
   según su prioridad y almacena el resultado en la cadena destino.
   No devuelve un valor, ya que modifica directamente dicha cadena. */
void convertirInfijaAPostfija(char *expresionInfija,
                              char *expresionPostfija) {

    char pila[MAX];
    int tope = -1, j = 0;

    /* Recorre la expresión carácter por carácter. */
    for (int i = 0; expresionInfija[i]; i++) {
        char caracter = expresionInfija[i];

        /* Agrega letras y números directamente al resultado. */
        if (isalnum(caracter))
            expresionPostfija[j++] = caracter;

        /* Almacena el paréntesis de apertura en la pila. */
        else if (caracter == '(')
            insertarPila(pila, &tope, caracter);

        /* Extrae operadores hasta encontrar el paréntesis de apertura. */
        else if (caracter == ')') {
            while (tope >= 0 && pila[tope] != '(')
                expresionPostfija[j++] = extraerPila(pila, &tope);

            if (tope >= 0)
                extraerPila(pila, &tope);
        }

        /* Compara la prioridad de los operadores y extrae
           los que tienen mayor o igual prioridad. */
        else if (identificarOperador(caracter)) {
            while (tope >= 0 && pila[tope] != '(' &&
                   obtenerPrioridad(pila[tope]) >= obtenerPrioridad(caracter))
                expresionPostfija[j++] = extraerPila(pila, &tope);

            insertarPila(pila, &tope, caracter);
        }
    }

    /* Extrae los operadores restantes de la pila
       y los agrega al resultado de la conversión. */
    while (tope >= 0)
        expresionPostfija[j++] = extraerPila(pila, &tope);

    expresionPostfija[j] = '\0'; // Indica el final de la cadena.
}

/* Prepara la expresión infija para realizar su conversión.
   Recibe la expresión original y una cadena donde se guardará
   el resultado. Primero elimina los espacios y posteriormente
   llama a la función que realiza la conversión a postfija. */
void prepararConversion(char *expresionInfija,
                        char *expresionPostfija) {

    char expresionLimpia[MAX];

    eliminarEspacios(expresionLimpia, expresionInfija);
    convertirInfijaAPostfija(expresionLimpia, expresionPostfija);
}

/* Controla la ejecución general del programa.
   Solicita la ubicación de un archivo de texto, lo abre en modo
   lectura y procesa sus expresiones línea por línea.
   Devuelve 0 cuando termina correctamente o 1 si no puede abrir
   el archivo solicitado. */
int main() {
    FILE *archivo;
    char ruta[200], expresionInfija[MAX], expresionPostfija[MAX];

    /* Solicita la ubicación del archivo de entrada. */
    printf("Ruta del archivo .txt: ");
    fgets(ruta, sizeof(ruta), stdin);

    /* Elimina el salto de línea de la ruta introducida. */
    ruta[strcspn(ruta, "\n")] = '\0';

    /* Abre el archivo en modo lectura.
       Devuelve un apuntador al archivo o NULL si ocurre un error. */
    archivo = fopen(ruta, "r");

    /* Comprueba si el archivo se abrió correctamente. */
    if (archivo == NULL) {
        printf("Error al abrir el archivo.\n");
        return 1;
    }

    /* Lee las expresiones, realiza su conversión
       y muestra los resultados en pantalla. */
    while (fgets(expresionInfija, MAX, archivo)) {
        printf("\nInfija: %s", expresionInfija);

        prepararConversion(expresionInfija, expresionPostfija);

        printf("Postfija: %s\n", expresionPostfija);
    }

    fclose(archivo); // Cierra el archivo al finalizar la lectura.

    return 0; // Indica que el programa terminó correctamente.
}
