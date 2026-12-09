# "VELOZPACK ORIENTE" — Gestor de Envíos y Encomiendas Exprés (Modelo A)

- **Institución:** Instituto Universitario Politécnico «Santiago Mariño» — Extensión Barcelona
- **Carrera:** Ingeniería de Sistemas
- **Asignatura:** Lenguaje de Programación I (Lapso 2026-II · Sección A)
- **Integrantes:** Abel Salazar / [Nombre del segundo integrante]

---

## Video Demo (YouTube)

- **Enlace del video (máx. 3 minutos, público o no listado):** `[Pegar aquí el enlace de YouTube]`

---

## Descripción del Sistema

**VELOZPACK ORIENTE** es una aplicación de consola desarrollada en **C estructurado** (todo el código va dentro de `main()`) para gestionar cotizaciones, facturación y el cierre de caja de una empresa de envíos y encomiendas exprés.

El programa valida las entradas del usuario mediante bucles `do-while` y limpieza del búfer (`while (getchar() != '\n');`), utiliza `strlen` y `strcmp` para cadenas y aplica secuencias de escape (`\n`, `\t`, `\"`, `\\`, `%%`) en el menú y en la guía de envío.

---

## Opciones del Menú Principal

- **[1] Envío Nacional Estándar**
  - Solicita remitente, destino, cliente frecuente (`S`/`N`), cupón, peso (`0.1` a `100.0 kg`), valor declarado (`>= 0`) y fragilidad (`1 = Sí`, `0 = No`).
  - Calcula tarifa por tramos (`$8.00` hasta `5 kg`; `$8.00 + (peso - 5) * $1.50` de más de `5` a `20 kg`; `$30.50 + (peso - 20) * $2.20` sobre `20 kg`), `2%` de seguro si el valor declarado supera `$100.00` y `15%` de recargo sobre la tarifa base si es frágil.

- **[2] Envío Nacional Exprés (24 h)**
  - Solicita remitente, destino, cliente frecuente (`S`/`N`), cupón, peso (`0.1` a `50.0 kg`) y zona (`1 = Cercana $12.00`, `2 = Media $18.00`, `3 = Lejana $25.00`).
  - Suma `$2.00` por cada kg adicional a partir de `2 kg` y un recargo fijo de `$10.00` si el peso supera `30 kg` y la zona es `3`.

- **[3] Envío Internacional**
  - Solicita remitente, destino, cliente frecuente (`S`/`N`), cupón, peso (`0.1` a `50.0 kg`), región (`1 = América $35.00`, `2 = Europa $50.00`, `3 = Asia/Otros $65.00`) más `$6.50` por kg, valor declarado y fragilidad.
  - Si es frágil y pesa más de `25 kg`, muestra el aviso de embalaje especial de carga y suma `$20.00`.

- **[4] Simulador de Peso Volumétrico**
  - Lee peso real (`kg`) y dimensiones en cm (`largo`, `ancho`, `alto > 0`) y calcula `pesoVol = (largo * ancho * alto) / 5000.0`.
  - Indica con `if-else` cuál se facturará y verifica con condicionales anidados si supera `120 x 80 x 80 cm` para advertir un recargo del `25%`.

- **[0] Salir y ver resumen del día**
  - Finaliza el bucle principal y muestra la cantidad de envíos facturados, el monto total recaudado y el envío de mayor monto de la sesión.

---

## Cómo Compilar y Ejecutar

Desde la terminal en Windows con compilador **GCC** (por ejemplo, en Visual Studio Code o MinGW):

```bash
gcc envios.c -o envios.exe -Wall -Wextra
.\envios.exe
```

---

## Casos de Prueba Verificados

| # | Escenario / Tipo de Prueba | Entradas Clave | Resultado Esperado y Verificado |
| :- | :--- | :--- | :--- |
| 1 | Entrada inválida en menú y remitente vacío | Menú: `a`, `-1`, `1`; Remitente: `""`, `"   "`, `"Abel Salazar"` | Rechaza letras/fuera de rango sin ciclarse, bloquea remitente vacío/espacios y continúa con el nombre válido. |
| 2 | Envío Nacional Estándar básico (tramo 1, sin recargos ni descuentos) | Opción `1`, Destino `"Caracas"`, Frecuente `N`, Cupón `"NINGUNO"`, Peso `3.0`, Valor `50`, Frágil `0` | Tarifa base `$8.00`, seguro `$0.00`, recargos `$0.00`, subtotal `$8.00`, descuento `$0.00`, IVA `$1.28`, total `$9.28`. |
| 3 | Envío Nacional Estándar combinado (tramo 2, seguro, frágil y descuento 15%) | Opción `1`, Destino `"Merida"`, Frecuente `S`, Cupón `"ENVI010"`, Peso `12.5`, Valor `200`, Frágil `1` | Tarifa base `$19.25`, seguro `$4.00`, recargo `$2.89`, subtotal `$26.14`, descuento `15%` (`-$3.92`), IVA `$3.55`, total `$25.77`. |
| 4 | Límite de tramo estándar y cupón no reconocido | Opción `1`, Peso `5.0` y `20.0`, Cupón `"PROMO99"` | Aplica exactamente el límite correspondiente del tramo (`$8.00` a `5.0 kg`), informa que el cupón no aplica descuento promocional y continúa sin error. |
| 5 | Envío Nacional Exprés con recargo por peso y zona 3 | Opción `2`, Peso `100` (rechazado), `32.0`, Zona `0`, `4`, `3`, Frecuente `s`, Cupón `"NINGUNO"` | Rechaza pesos/zonas inválidos; calcula tarifa base `$85.00`, recargo `$10.00`, subtotal `$95.00`, descuento `10%` (`-$9.50`), IVA `$13.68`, total `$99.18`. |
| 6 | Envío Internacional con restricción aérea (>25 kg y frágil) | Opción `3`, Destino `"Madrid"`, Peso `26.0`, Región `4` (rechazada), `2`, Valor `150`, Frágil `1`, Frecuente `N` | Muestra aviso de embalaje especial (`+$20.00`), tarifa base `$219.00`, subtotal `$239.00`, IVA `$38.24`, total `$277.24`. |
| 7 | Simulador Volumétrico con exceso de dimensiones | Opción `4`, Peso real `10.0`, Dimensiones `0`, `-10`, luego `130 x 90 x 90` | Rechaza valores `<= 0`, calcula peso volumétrico `210.60 kg`, elige peso volumétrico, advierte recargo del `25%` y no altera el resumen de ventas. |
| 8 | Repetición hasta salir y resumen del día | Opción `0` tras realizar los envíos anteriores | Sale del bucle `do-while` y muestra el total de envíos facturados, el monto total acumulado y el envío de mayor monto de la sesión. |