# Analizador de Reconocimiento Directo (AFD)

Este proyecto implementa un **Autómata Finito Determinista (AFD)** para reconocer cuatro tipos de tokens específicos:

* **ID:** Identificadores que comienzan con letra y siguen con letras o números.
* **ENTERO:** Secuencias de dígitos numéricos.
* **SUMA:** El carácter individual `+`.
* **INCREMENTO:** La secuencia exacta `++`.

## Requisitos

1. Un compilador de C (como **GCC**).
2. **Python 3.x** instalado.
3. Un archivo llamado `entrada.txt` con las cadenas a evaluar (una por línea).

---

## Uso en C

La versión en C recibe el nombre del archivo como un argumento en la terminal.

1. **Compilar:**
```bash
gcc lexes.c -o lexes

```


2. **Ejecutar:**
```bash
./lexes entrada.txt

```



---

## Uso en Python

La versión en Python lee el archivo directamente (asegúrate de que el archivo se llame `lexes.py`).

1. **Ejecutar:**
```bash
python3 lexes.py

```


*(Nota: El script de Python busca automáticamente el archivo `entrada.txt` en la misma carpeta).*

---

## Lógica del Autómata (Estados)

El programa transita por los siguientes estados según el carácter leído:

| Estado | Significado | Transición Siguiente |
| --- | --- | --- |
| **0** | Inicio | Letra → 1, Dígito → 2, `+` → 3 |
| **1** | ID | Letra/Número → 1, Otro → Error |
| **2** | Entero | Dígito → 2, Otro → Error |
| **3** | Suma | `+` → 4, Otro → Error |
| **4** | Incremento | Cualquier carácter → Error |

---

## Ejemplo de `entrada.txt`

```text
variable1
12345
+
++
a
9
temp_var
12.5
+1
+++

```

---

