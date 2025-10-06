# Concurrent Web Server for Goldbach Sums and Prime Factorization

## Project Description
The goal of this project is to develop a **concurrent and distributed web server** that implements two web applications:
1. One that allows visitors to obtain **Goldbach sums** of given numbers.  
2. Another that computes the **prime factorization** of user-provided numbers.

**Goldbach’s Conjecture** states that every even number greater than 2 can be written as the sum of two prime numbers.  
Goldbach sums are all the pairs of prime numbers that add up to a given number.  
**Prime Factorization** consists of finding the prime numbers that multiply to form a given number.

This project is based on an existing codebase and requires understanding its operation to continue development.

---

## Problem to Solve

This project addresses the need for a **web-based platform** that allows users to calculate **Goldbach sums** and **prime factorizations** efficiently and concurrently.

The system must be capable of:
- Handling **multiple user requests simultaneously** using concurrency (threads or processes).
- Performing **accurate mathematical computations** without blocking.
- Ensuring that multiple users can connect at the same time and make repeated requests independently.

Additionally, the server must handle termination signals such as `CTRL+C` or `kill` gracefully, ensuring proper cleanup:
- No new connections are accepted.
- All active threads finish their work safely before shutting down.

---

## Main Features

- **Concurrent Web Server**  
  Handles multiple simultaneous requests efficiently using multi-threading or multiprocessing techniques.

- **Goldbach Sums Application**  
  Users can input one or more positive integers and receive all possible Goldbach prime sums for each number.

- **Prime Factorization Application**  
  Users can input one or more integers and receive their complete prime factorization.

- **Graceful Shutdown**  
  When stopped using `CTRL+C` or `kill`, the server performs proper cleanup, stops accepting new connections, and waits for all worker threads to finish their tasks.




### Manual de Uso del Programa

Este manual te guiará en la compilación y ejecución de tu programa para la calculadora de sumas de Goldbach y factorización prima.

##### Requisitos
El programa debe ser ejecutado en un sistema POSIX, además necesita contar con el compilador g++ para poder ejecutar el archivo makefile.
En caso de no contar con el compilador se puede instalar ingresando las siguientes lineas en la terminal.
```sh
 sudo apt install build-essential
```
Esto instalará las herramientas y librerías necesarias para la compilación junto con el compilador g++.
#### 1. Compilación

Para compilar el proyecto, abre la terminal en el directorio raíz del proyecto y ejecuta el siguiente comando:

```sh
make
```

Este comando ejecutará el proceso de compilación, generando los archivos binarios necesarios para ejecutar la aplicación.

#### 2. Ejecución

Una vez que la compilación haya finalizado correctamente, puedes iniciar el servidor web utilizando el comando siguiente:

```sh
bin/cquest_concurrente_2024a <puerto> <#hilos>
```

Donde:

- `<puerto>` es el puerto en el que deseas que el servidor escuche (por ejemplo, 2121).
- `<#hilos>` es el número de hilos que deseas utilizar. Este parámetro es opcional. Si no se proporciona, se utilizarán los hilos disponibles en el sistema.

Ejemplo de ejecución con ambos parámetros:

```sh
bin/cquest_concurrente_2024a 2121 4
```

Ejemplo de ejecución sin el parámetro opcional (usando todos los hilos disponibles en el sistema):

```sh
bin/cquest_concurrente_2024a 2121
```

#### 3. Uso de la Aplicación Web

Una vez que el servidor esté en funcionamiento, abre tu navegador web favorito y dirígete a la siguiente URL:

```
http://localhost:<puerto>
```

Sustituye `<puerto>` por el número de puerto que especificaste al ejecutar el comando (por ejemplo, 2121).

### Funcionalidades de la Aplicación Web

En la página principal de la aplicación web, encontrarás una calculadora para las sumas de Goldbach y la factorización prima.

1. **Calculadora de Sumas de Goldbach**:
   - Introduce uno o varios números separados por comas en el campo correspondiente.
   - Haz clic en el botón para calcular las sumas de Goldbach.

2. **Calculadora de Factorización Prima**:
   - Introduce un número o varios separados por comas en el campo correspondiente.
   - Haz clic en el botón para factorizar el número en sus factores primos.

# Creditos 
Este programa fue desarrollado por: 
- Jose David Carrillo Sibaja C01731
- Sebastian Arce Flores C10577
- Yerlan Irola Rodriguez C13851
- Jeshua Kantrell Reyes Carmona C06447
