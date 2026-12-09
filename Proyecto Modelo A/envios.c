/*
- Sistema: "VELOZPACK ORIENTE" - Gestor de Envios y Encomiendas Expres
- Modelo: Modelo A
- Integrante: Abel Salazar (Ingenieria de Sistemas - PSM)
 */

#include <stdio.h>
#include <string.h>

int main() {
    /* Constantes de tarifas, recargos, descuentos e impuestos */
    const double TARIFA_EST_TRAMO1_MAX = 8.00;
    const double TARIFA_EST_TRAMO2_BASE = 8.00;
    const double TARIFA_EST_TRAMO3_BASE = 30.50;
    const double TARIFA_EST_TRAMO2_KG = 1.50;
    const double TARIFA_EST_TRAMO3_KG = 2.20;
    const double SEGURO_EST_PORC = 0.02;
    const double FRAGIL_EST_PORC = 0.15;

    const double TARIFA_EXP_Z1 = 12.00;
    const double TARIFA_EXP_Z2 = 18.00;
    const double TARIFA_EXP_Z3 = 25.00;
    const double TARIFA_EXP_KG_EXTRA = 2.00;
    const double RECARGO_EXP_Z3_30KG = 10.00;

    const double TARIFA_INT_R1 = 35.00;
    const double TARIFA_INT_R2 = 50.00;
    const double TARIFA_INT_R3 = 65.00;
    const double TARIFA_INT_KG = 6.50;
    const double RECARGO_INT_FRAGIL_25KG = 20.00;

    const double FACTOR_VOLUMETRICO = 5000.0;
    const double RECARGO_VOL_GRANDE = 0.25;
    const double IVA_PORC = 0.16;

    /* Acumuladores y contadores de la sesion (solo se reinician al iniciar el programa) */
    int totalEnviosFacturados = 0;
    double montoTotalRecaudado = 0.0;
    double mayorMontoEnvio = 0.0;
    char mejorRemitente[50] = "Ninguno";
    char mejorDestino[50] = "Ninguno";
    int hayEnvioRegistrado = 0;

    /* Variables de control y datos por operacion */
    int opcionMenu = 0;
    int entradaValida = 0;
    char remitente[50];
    char destino[50];
    char esFrecuente = 'N';
    char cupon[50];

    /* Bucle principal del sistema hasta elegir la opcion 0 */
    do {
        /* Reinicio de variables de la operacion actual al inicio de cada iteracion */
        double peso = 0.0;
        double valorDeclarado = 0.0;
        int esFragil = 0;
        int zona = 0;
        int region = 0;
        double largo = 0.0, ancho = 0.0, alto = 0.0;
        double pesoVol = 0.0;

        double tarifaBase = 0.0;
        double seguroMonto = 0.0;
        double recargoMonto = 0.0;
        double subtotal = 0.0;
        double porcDescuento = 0.0;
        double descuentoMonto = 0.0;
        double baseImponible = 0.0;
        double ivaMonto = 0.0;
        double totalPagar = 0.0;
        int aplicaFactura = 0;
        char tipoServicio[40] = "";

        int i = 0;
        int len = 0;
        int tieneTexto = 0;

        /* Menu principal con secuencias de escape para estetica y alineacion */
        printf("\n\n\t/========================================================\\\n");
        printf("\t|   \"VELOZPACK ORIENTE\" - MENU PRINCIPAL DE ENCOMIENDAS  |\n");
        printf("\t\\========================================================/\n\n");
        printf("\t[1] Envio Nacional Estandar\t\t(Tarifas por tramos)\n");
        printf("\t[2] Envio Nacional Expres\t\t(Entrega en 24 horas)\n");
        printf("\t[3] Envio Internacional\t\t(America / Europa / Asia)\n");
        printf("\t[4] Simulador Volumetrico\t\t(Largo x Ancho x Alto)\n");
        printf("\t[0] Salir y ver resumen del dia\t(Cierre y estadisticas)\n\n");

        /* Validacion de la opcion del menu (0 a 4) evitando letras o ciclos infinitos */
        do {
            entradaValida = 1;
            printf("\tSeleccione una opcion (0-4): ");
            if (scanf("%d", &opcionMenu) != 1) {
                printf("\t[!] Error: Debe ingresar un numero entero valido (0-4).\n");
                while (getchar() != '\n');
                entradaValida = 0;
            } else {
                while (getchar() != '\n');
                if (opcionMenu < 0 || opcionMenu > 4) {
                    printf("\t[!] Error: La opcion debe estar entre 0 y 4.\n");
                    entradaValida = 0;
                }
            }
        } while (!entradaValida);

        /* Seleccion de modulo segun la opcion elegida */
        switch (opcionMenu) {
            case 1: {
                strcpy(tipoServicio, "Nacional Estandar");
                aplicaFactura = 1;

                printf("\n\t--- Datos del envio y cliente ---\n");

                /* Validacion de nombre del remitente (no vacio ni solo espacios) */
                do {
                    tieneTexto = 0;
                    printf("\tNombre del remitente (max. 49 caracteres): ");
                    if (fgets(remitente, sizeof(remitente), stdin) != NULL) {
                        len = (int)strlen(remitente);
                        if (len > 0 && remitente[len - 1] == '\n') {
                            remitente[len - 1] = '\0';
                            len--;
                        }
                        for (i = 0; i < len; i++) {
                            if (remitente[i] != ' ' && remitente[i] != '\t') {
                                tieneTexto = 1;
                            }
                        }
                    }
                    if (strlen(remitente) == 0 || tieneTexto == 0) {
                        printf("\t[!] Error: El nombre del remitente no puede quedar vacio.\n");
                    }
                } while (strlen(remitente) == 0 || tieneTexto == 0);

                /* Validacion de ciudad o pais de destino (no vacio ni solo espacios) */
                do {
                    tieneTexto = 0;
                    printf("\tCiudad o pais de destino: ");
                    if (fgets(destino, sizeof(destino), stdin) != NULL) {
                        len = (int)strlen(destino);
                        if (len > 0 && destino[len - 1] == '\n') {
                            destino[len - 1] = '\0';
                            len--;
                        }
                        for (i = 0; i < len; i++) {
                            if (destino[i] != ' ' && destino[i] != '\t') {
                                tieneTexto = 1;
                            }
                        }
                    }
                    if (strlen(destino) == 0 || tieneTexto == 0) {
                        printf("\t[!] Error: El destino no puede quedar vacio.\n");
                    }
                } while (strlen(destino) == 0 || tieneTexto == 0);

                /* Validacion de cliente frecuente ('S'/'s' o 'N'/'n') */
                do {
                    entradaValida = 1;
                    printf("\tEs cliente frecuente? (S/N): ");
                    if (scanf(" %c", &esFrecuente) != 1) {
                        entradaValida = 0;
                    }
                    while (getchar() != '\n');
                    if (esFrecuente != 'S' && esFrecuente != 's' &&
                        esFrecuente != 'N' && esFrecuente != 'n') {
                        printf("\t[!] Error: Ingrese 'S' para Si o 'N' para No.\n");
                        entradaValida = 0;
                    }
                } while (!entradaValida);

                /* Lectura de codigo promocional y aviso si no coincide con ENVI010 o NINGUNO */
                printf("\tCodigo promocional (ej. ENVI010 o NINGUNO): ");
                if (fgets(cupon, sizeof(cupon), stdin) != NULL) {
                    len = (int)strlen(cupon);
                    if (len > 0 && cupon[len - 1] == '\n') {
                        cupon[len - 1] = '\0';
                    }
                }
                if (strlen(cupon) > 0 &&
                    strcmp(cupon, "ENVI010") != 0 &&
                    strcmp(cupon, "NINGUNO") != 0) {
                    printf("\t[i] Aviso: El codigo '%s' no aplica descuento promocional.\n", cupon);
                }

                printf("\n\t--- Detalles del paquete ---\n");

                /* Validacion de peso (0.1 a 100.0 kg) */
                do {
                    entradaValida = 1;
                    printf("\tPeso del paquete en kg (0.1 a 100.0): ");
                    if (scanf("%lf", &peso) != 1) {
                        printf("\t[!] Error: Ingrese un valor numerico para el peso.\n");
                        while (getchar() != '\n');
                        entradaValida = 0;
                    } else {
                        while (getchar() != '\n');
                        if (peso < 0.1 || peso > 100.0) {
                            printf("\t[!] Error: El peso debe estar entre 0.1 y 100.0 kg.\n");
                            entradaValida = 0;
                        }
                    }
                } while (!entradaValida);

                /* Validacion de valor declarado (>= 0.0) */
                do {
                    entradaValida = 1;
                    printf("\tValor declarado en USD (>= 0): ");
                    if (scanf("%lf", &valorDeclarado) != 1) {
                        printf("\t[!] Error: Ingrese un monto numerico valido.\n");
                        while (getchar() != '\n');
                        entradaValida = 0;
                    } else {
                        while (getchar() != '\n');
                        if (valorDeclarado < 0.0) {
                            printf("\t[!] Error: El valor declarado no puede ser negativo.\n");
                            entradaValida = 0;
                        }
                    }
                } while (!entradaValida);

                /* Validacion de fragilidad (1 = Si, 0 = No) */
                do {
                    entradaValida = 1;
                    printf("\tEl paquete es fragil? (1 = Si, 0 = No): ");
                    if (scanf("%d", &esFragil) != 1) {
                        printf("\t[!] Error: Ingrese 1 (Si) o 0 (No).\n");
                        while (getchar() != '\n');
                        entradaValida = 0;
                    } else {
                        while (getchar() != '\n');
                        if (esFragil != 0 && esFragil != 1) {
                            printf("\t[!] Error: Solo se acepta 1 para Si o 0 para No.\n");
                            entradaValida = 0;
                        }
                    }
                } while (!entradaValida);

                /* Calculo de tarifa base por tramos */
                if (peso <= 5.0) {
                    tarifaBase = TARIFA_EST_TRAMO1_MAX;
                } else if (peso <= 20.0) {
                    tarifaBase = TARIFA_EST_TRAMO2_BASE + (peso - 5.0) * TARIFA_EST_TRAMO2_KG;
                } else {
                    tarifaBase = TARIFA_EST_TRAMO3_BASE + (peso - 20.0) * TARIFA_EST_TRAMO3_KG;
                }

                /* Calculo de seguro y recargo por fragilidad */
                if (valorDeclarado > 100.0) {
                    seguroMonto = valorDeclarado * SEGURO_EST_PORC;
                }
                if (esFragil == 1) {
                    recargoMonto = tarifaBase * FRAGIL_EST_PORC;
                }
                break;
            }

            case 2: {
                strcpy(tipoServicio, "Nacional Expres 24h");
                aplicaFactura = 1;

                printf("\n\t--- Datos del envio y cliente ---\n");

                /* Validacion de nombre del remitente */
                do {
                    tieneTexto = 0;
                    printf("\tNombre del remitente (max. 49 caracteres): ");
                    if (fgets(remitente, sizeof(remitente), stdin) != NULL) {
                        len = (int)strlen(remitente);
                        if (len > 0 && remitente[len - 1] == '\n') {
                            remitente[len - 1] = '\0';
                            len--;
                        }
                        for (i = 0; i < len; i++) {
                            if (remitente[i] != ' ' && remitente[i] != '\t') {
                                tieneTexto = 1;
                            }
                        }
                    }
                    if (strlen(remitente) == 0 || tieneTexto == 0) {
                        printf("\t[!] Error: El nombre del remitente no puede quedar vacio.\n");
                    }
                } while (strlen(remitente) == 0 || tieneTexto == 0);

                /* Validacion de destino */
                do {
                    tieneTexto = 0;
                    printf("\tCiudad o pais de destino: ");
                    if (fgets(destino, sizeof(destino), stdin) != NULL) {
                        len = (int)strlen(destino);
                        if (len > 0 && destino[len - 1] == '\n') {
                            destino[len - 1] = '\0';
                            len--;
                        }
                        for (i = 0; i < len; i++) {
                            if (destino[i] != ' ' && destino[i] != '\t') {
                                tieneTexto = 1;
                            }
                        }
                    }
                    if (strlen(destino) == 0 || tieneTexto == 0) {
                        printf("\t[!] Error: El destino no puede quedar vacio.\n");
                    }
                } while (strlen(destino) == 0 || tieneTexto == 0);

                /* Validacion de cliente frecuente */
                do {
                    entradaValida = 1;
                    printf("\tEs cliente frecuente? (S/N): ");
                    if (scanf(" %c", &esFrecuente) != 1) {
                        entradaValida = 0;
                    }
                    while (getchar() != '\n');
                    if (esFrecuente != 'S' && esFrecuente != 's' &&
                        esFrecuente != 'N' && esFrecuente != 'n') {
                        printf("\t[!] Error: Ingrese 'S' para Si o 'N' para No.\n");
                        entradaValida = 0;
                    }
                } while (!entradaValida);

                /* Lectura de codigo promocional y aviso si no coincide con ENVI010 o NINGUNO */
                printf("\tCodigo promocional (ej. ENVI010 o NINGUNO): ");
                if (fgets(cupon, sizeof(cupon), stdin) != NULL) {
                    len = (int)strlen(cupon);
                    if (len > 0 && cupon[len - 1] == '\n') {
                        cupon[len - 1] = '\0';
                    }
                }
                if (strlen(cupon) > 0 &&
                    strcmp(cupon, "ENVI010") != 0 &&
                    strcmp(cupon, "NINGUNO") != 0) {
                    printf("\t[i] Aviso: El codigo '%s' no aplica descuento promocional.\n", cupon);
                }

                printf("\n\t--- Detalles del paquete ---\n");

                /* Validacion de peso (0.1 a 50.0 kg) */
                do {
                    entradaValida = 1;
                    printf("\tPeso del paquete en kg (0.1 a 50.0): ");
                    if (scanf("%lf", &peso) != 1) {
                        printf("\t[!] Error: Ingrese un valor numerico para el peso.\n");
                        while (getchar() != '\n');
                        entradaValida = 0;
                    } else {
                        while (getchar() != '\n');
                        if (peso < 0.1 || peso > 50.0) {
                            printf("\t[!] Error: El peso debe estar entre 0.1 y 50.0 kg.\n");
                            entradaValida = 0;
                        }
                    }
                } while (!entradaValida);

                /* Validacion de zona (1 = Cercana, 2 = Media, 3 = Lejana) */
                do {
                    entradaValida = 1;
                    printf("\tZona de envio (1 = Cercana, 2 = Media, 3 = Lejana): ");
                    if (scanf("%d", &zona) != 1) {
                        printf("\t[!] Error: Ingrese una zona valida (1, 2 o 3).\n");
                        while (getchar() != '\n');
                        entradaValida = 0;
                    } else {
                        while (getchar() != '\n');
                        if (zona < 1 || zona > 3) {
                            printf("\t[!] Error: La zona debe ser 1, 2 o 3.\n");
                            entradaValida = 0;
                        }
                    }
                } while (!entradaValida);

                /* Tarifa base por zona */
                if (zona == 1) {
                    tarifaBase = TARIFA_EXP_Z1;
                } else if (zona == 2) {
                    tarifaBase = TARIFA_EXP_Z2;
                } else {
                    tarifaBase = TARIFA_EXP_Z3;
                }

                /* Suma por cada kg adicional a partir de 2 kg */
                if (peso > 2.0) {
                    tarifaBase += (peso - 2.0) * TARIFA_EXP_KG_EXTRA;
                }

                /* Condicion compuesta: peso > 30 kg y zona == 3 */
                if (peso > 30.0 && zona == 3) {
                    recargoMonto += RECARGO_EXP_Z3_30KG;
                }
                break;
            }

            case 3: {
                strcpy(tipoServicio, "Internacional");
                aplicaFactura = 1;

                printf("\n\t--- Datos del envio y cliente ---\n");

                /* Validacion de nombre del remitente */
                do {
                    tieneTexto = 0;
                    printf("\tNombre del remitente (max. 49 caracteres): ");
                    if (fgets(remitente, sizeof(remitente), stdin) != NULL) {
                        len = (int)strlen(remitente);
                        if (len > 0 && remitente[len - 1] == '\n') {
                            remitente[len - 1] = '\0';
                            len--;
                        }
                        for (i = 0; i < len; i++) {
                            if (remitente[i] != ' ' && remitente[i] != '\t') {
                                tieneTexto = 1;
                            }
                        }
                    }
                    if (strlen(remitente) == 0 || tieneTexto == 0) {
                        printf("\t[!] Error: El nombre del remitente no puede quedar vacio.\n");
                    }
                } while (strlen(remitente) == 0 || tieneTexto == 0);

                /* Validacion de destino */
                do {
                    tieneTexto = 0;
                    printf("\tCiudad o pais de destino: ");
                    if (fgets(destino, sizeof(destino), stdin) != NULL) {
                        len = (int)strlen(destino);
                        if (len > 0 && destino[len - 1] == '\n') {
                            destino[len - 1] = '\0';
                            len--;
                        }
                        for (i = 0; i < len; i++) {
                            if (destino[i] != ' ' && destino[i] != '\t') {
                                tieneTexto = 1;
                            }
                        }
                    }
                    if (strlen(destino) == 0 || tieneTexto == 0) {
                        printf("\t[!] Error: El destino no puede quedar vacio.\n");
                    }
                } while (strlen(destino) == 0 || tieneTexto == 0);

                /* Validacion de cliente frecuente */
                do {
                    entradaValida = 1;
                    printf("\tEs cliente frecuente? (S/N): ");
                    if (scanf(" %c", &esFrecuente) != 1) {
                        entradaValida = 0;
                    }
                    while (getchar() != '\n');
                    if (esFrecuente != 'S' && esFrecuente != 's' &&
                        esFrecuente != 'N' && esFrecuente != 'n') {
                        printf("\t[!] Error: Ingrese 'S' para Si o 'N' para No.\n");
                        entradaValida = 0;
                    }
                } while (!entradaValida);

                /* Lectura de codigo promocional y aviso si no coincide con ENVI010 o NINGUNO */
                printf("\tCodigo promocional (ej. ENVI010 o NINGUNO): ");
                if (fgets(cupon, sizeof(cupon), stdin) != NULL) {
                    len = (int)strlen(cupon);
                    if (len > 0 && cupon[len - 1] == '\n') {
                        cupon[len - 1] = '\0';
                    }
                }
                if (strlen(cupon) > 0 &&
                    strcmp(cupon, "ENVI010") != 0 &&
                    strcmp(cupon, "NINGUNO") != 0) {
                    printf("\t[i] Aviso: El codigo '%s' no aplica descuento promocional.\n", cupon);
                }

                printf("\n\t--- Detalles del paquete ---\n");

                /* Validacion de peso (0.1 a 50.0 kg) */
                do {
                    entradaValida = 1;
                    printf("\tPeso del paquete en kg (0.1 a 50.0): ");
                    if (scanf("%lf", &peso) != 1) {
                        printf("\t[!] Error: Ingrese un valor numerico para el peso.\n");
                        while (getchar() != '\n');
                        entradaValida = 0;
                    } else {
                        while (getchar() != '\n');
                        if (peso < 0.1 || peso > 50.0) {
                            printf("\t[!] Error: El peso debe estar entre 0.1 y 50.0 kg.\n");
                            entradaValida = 0;
                        }
                    }
                } while (!entradaValida);

                /* Validacion de region (1 = America, 2 = Europa, 3 = Asia/Otros) */
                do {
                    entradaValida = 1;
                    printf("\tRegion de destino (1 = America, 2 = Europa, 3 = Asia/Otros): ");
                    if (scanf("%d", &region) != 1) {
                        printf("\t[!] Error: Ingrese una region valida (1, 2 o 3).\n");
                        while (getchar() != '\n');
                        entradaValida = 0;
                    } else {
                        while (getchar() != '\n');
                        if (region < 1 || region > 3) {
                            printf("\t[!] Error: La region debe ser 1, 2 o 3.\n");
                            entradaValida = 0;
                        }
                    }
                } while (!entradaValida);

                /* Validacion de valor declarado (>= 0.0) */
                do {
                    entradaValida = 1;
                    printf("\tValor declarado en USD (>= 0): ");
                    if (scanf("%lf", &valorDeclarado) != 1) {
                        printf("\t[!] Error: Ingrese un monto numerico valido.\n");
                        while (getchar() != '\n');
                        entradaValida = 0;
                    } else {
                        while (getchar() != '\n');
                        if (valorDeclarado < 0.0) {
                            printf("\t[!] Error: El valor declarado no puede ser negativo.\n");
                            entradaValida = 0;
                        }
                    }
                } while (!entradaValida);

                /* Validacion de fragilidad (1 = Si, 0 = No) */
                do {
                    entradaValida = 1;
                    printf("\tEl paquete es fragil? (1 = Si, 0 = No): ");
                    if (scanf("%d", &esFragil) != 1) {
                        printf("\t[!] Error: Ingrese 1 (Si) o 0 (No).\n");
                        while (getchar() != '\n');
                        entradaValida = 0;
                    } else {
                        while (getchar() != '\n');
                        if (esFragil != 0 && esFragil != 1) {
                            printf("\t[!] Error: Solo se acepta 1 para Si o 0 para No.\n");
                            entradaValida = 0;
                        }
                    }
                } while (!entradaValida);

                /* Tarifa base por region + costo por kg */
                if (region == 1) {
                    tarifaBase = TARIFA_INT_R1 + (peso * TARIFA_INT_KG);
                } else if (region == 2) {
                    tarifaBase = TARIFA_INT_R2 + (peso * TARIFA_INT_KG);
                } else {
                    tarifaBase = TARIFA_INT_R3 + (peso * TARIFA_INT_KG);
                }

                /* Restriccion aerea: fragil y peso > 25 kg */
                if (esFragil == 1 && peso > 25.0) {
                    printf("\t[AVISO] Requiere embalaje especial de carga (+$%.2f).\n",
                           RECARGO_INT_FRAGIL_25KG);
                    recargoMonto += RECARGO_INT_FRAGIL_25KG;
                }
                break;
            }

            case 4: {
                aplicaFactura = 0;

                printf("\n\t--- Dimensiones del paquete ---\n");

                /* Validacion de peso real (> 0) */
                do {
                    entradaValida = 1;
                    printf("\tPeso real del paquete en kg (> 0): ");
                    if (scanf("%lf", &peso) != 1) {
                        printf("\t[!] Error: Ingrese un peso real numerico.\n");
                        while (getchar() != '\n');
                        entradaValida = 0;
                    } else {
                        while (getchar() != '\n');
                        if (peso <= 0.0) {
                            printf("\t[!] Error: El peso real debe ser mayor que 0.\n");
                            entradaValida = 0;
                        }
                    }
                } while (!entradaValida);

                /* Validacion de largo en cm (> 0) */
                do {
                    entradaValida = 1;
                    printf("\tLargo en cm (> 0): ");
                    if (scanf("%lf", &largo) != 1) {
                        printf("\t[!] Error: Ingrese un largo numerico valido.\n");
                        while (getchar() != '\n');
                        entradaValida = 0;
                    } else {
                        while (getchar() != '\n');
                        if (largo <= 0.0) {
                            printf("\t[!] Error: El largo debe ser mayor que 0 cm.\n");
                            entradaValida = 0;
                        }
                    }
                } while (!entradaValida);

                /* Validacion de ancho en cm (> 0) */
                do {
                    entradaValida = 1;
                    printf("\tAncho en cm (> 0): ");
                    if (scanf("%lf", &ancho) != 1) {
                        printf("\t[!] Error: Ingrese un ancho numerico valido.\n");
                        while (getchar() != '\n');
                        entradaValida = 0;
                    } else {
                        while (getchar() != '\n');
                        if (ancho <= 0.0) {
                            printf("\t[!] Error: El ancho debe ser mayor que 0 cm.\n");
                            entradaValida = 0;
                        }
                    }
                } while (!entradaValida);

                /* Validacion de alto en cm (> 0) */
                do {
                    entradaValida = 1;
                    printf("\tAlto en cm (> 0): ");
                    if (scanf("%lf", &alto) != 1) {
                        printf("\t[!] Error: Ingrese un alto numerico valido.\n");
                        while (getchar() != '\n');
                        entradaValida = 0;
                    } else {
                        while (getchar() != '\n');
                        if (alto <= 0.0) {
                            printf("\t[!] Error: El alto debe ser mayor que 0 cm.\n");
                            entradaValida = 0;
                        }
                    }
                } while (!entradaValida);

                /* Calculo del peso volumetrico y comparacion con peso real */
                pesoVol = (largo * ancho * alto) / FACTOR_VOLUMETRICO;
                printf("\n\t--- Resultado del Simulador Volumetrico ---\n");
                printf("\tPeso real:\t\t%.2f kg\n", peso);
                printf("\tPeso volumetrico:\t%.2f kg\n", pesoVol);

                if (pesoVol > peso) {
                    printf("\tCriterio a facturar:\tPeso Volumetrico (%.2f kg)\n", pesoVol);
                } else {
                    printf("\tCriterio a facturar:\tPeso Real (%.2f kg)\n", peso);
                }

                /* Condicionales anidados para verificar dimensiones mayores a 120 x 80 x 80 cm */
                if (largo > 120.0) {
                    if (ancho > 80.0) {
                        if (alto > 80.0) {
                            printf("\t[!] Advertencia: Supera 120x80x80 cm. Recargo estimado del %.0f%%.\n",
                                   RECARGO_VOL_GRANDE * 100.0);
                        }
                    }
                }
                break;
            }

            case 0:
                aplicaFactura = 0;
                break;

            default:
                aplicaFactura = 0;
                break;
        }

        /* Calculo de subtotal, descuentos con if anidado, IVA, guia y acumulados para opciones 1, 2 y 3 */
        if (aplicaFactura == 1) {
            subtotal = tarifaBase + seguroMonto + recargoMonto;

            /* Descuentos con condicionales anidados y comparacion de cupon con strcmp */
            if ((esFrecuente == 'S' || esFrecuente == 's') && subtotal >= 20.0) {
                porcDescuento = 0.10;
                if (strcmp(cupon, "ENVI010") == 0) {
                    porcDescuento = 0.15;
                }
            } else {
                if (strcmp(cupon, "ENVI010") == 0) {
                    porcDescuento = 0.05;
                } else {
                    porcDescuento = 0.0;
                }
            }

            descuentoMonto = subtotal * porcDescuento;
            baseImponible = subtotal - descuentoMonto;
            ivaMonto = baseImponible * IVA_PORC;
            totalPagar = baseImponible + ivaMonto;

            /* Emision de la guia formateada con secuencias de escape */
            printf("\n\t/========================================================\\\n");
            printf("\t|        \"VELOZPACK ORIENTE\" - GUIA DE ENVIO             |\n");
            printf("\t\\========================================================/\n");
            printf("\tRemitente:\t\t%s\n", remitente);
            printf("\tDestino:\t\t%s [%s]\n", destino, tipoServicio);
            printf("\tPeso:\t\t\t%.2f kg\n", peso);
            if (opcionMenu == 1 || opcionMenu == 3) {
                printf("\tFragil:\t\t\t%s\n", (esFragil == 1) ? "Si" : "No");
            }
            printf("\t--------------------------------------------------------\n");
            printf("\tTarifa base:\t\t$\t%.2f\n", tarifaBase);
            printf("\tSeguro:\t\t\t$\t%.2f\n", seguroMonto);
            printf("\tRecargos:\t\t$\t%.2f\n", recargoMonto);
            printf("\tSubtotal:\t\t$\t%.2f\n", subtotal);
            printf("\tDescuento (%.0f%%):\t-$%.2f\n", porcDescuento * 100.0, descuentoMonto);
            printf("\tBase imponible:\t\t$\t%.2f\n", baseImponible);
            printf("\tIVA (%.0f%%):\t\t$\t%.2f\n", IVA_PORC * 100.0, ivaMonto);
            printf("\t--------------------------------------------------------\n");
            printf("\tTOTAL A PAGAR:\t\t$\t%.2f\n", totalPagar);
            printf("\t\\========================================================/\n");

            /* Actualizacion de acumuladores y estadisticas de la sesion */
            totalEnviosFacturados++;
            montoTotalRecaudado += totalPagar;

            if (hayEnvioRegistrado == 0 || totalPagar > mayorMontoEnvio) {
                mayorMontoEnvio = totalPagar;
                strcpy(mejorRemitente, remitente);
                strcpy(mejorDestino, destino);
                hayEnvioRegistrado = 1;
            }
        }

    } while (opcionMenu != 0);

    /* Resumen acumulado de la sesion al salir con opcion 0 */
    printf("\n\t/========================================================\\\n");
    printf("\t|        \"VELOZPACK ORIENTE\" - RESUMEN DEL DIA           |\n");
    printf("\t\\========================================================/\n");
    printf("\tEnvios facturados:\t%d\n", totalEnviosFacturados);
    printf("\tTotal recaudado:\t$\t%.2f\n", montoTotalRecaudado);
    if (hayEnvioRegistrado == 1) {
        printf("\tEnvio de mayor monto:\t$\t%.2f (%s -> %s)\n",
               mayorMontoEnvio, mejorRemitente, mejorDestino);
    } else {
        printf("\tEnvio de mayor monto:\tN/A (Sin envios facturados)\n");
    }
    printf("\t\\========================================================/\n");
    printf("\tGracias por usar \"VELOZPACK ORIENTE\". Hasta pronto.\n\n");

    return 0;
}
