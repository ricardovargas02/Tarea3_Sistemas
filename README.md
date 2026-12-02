# Tarea 3 - Sistemas Operativos


**Integrantes:** Daniel Carmona y Ricardo Vargas  
**Universidad:** Universidad Diego Portales


## Descripción


Simulador de asignación de archivos en disco desarrollado en C++17 en un entorno UNIX (Linux). Permite comparar los mecanismos de asignación contigua, enlazada e indexada mediante la creación, eliminación y acceso a archivos simulados, sin almacenar datos reales en un dispositivo.

## Link del video

https://drive.google.com/file/d/1RRhhbObh-QfRoQJUcyPImbiEwhz1m8wX/view

## Compilación y ejecución


Para compilar el programa se requiere g++ compatible con C++17 y make.


Desde la carpeta principal del repositorio, ejecutar:
bash
make clean
make
./simulador


El Makefile utiliza las opciones de compilación exigidas en la rúbrica. También se puede compilar directamente mediante:
bash
g++ -Wall -Wextra -std=c++17 main.cpp disco/disco.cpp asignacion/asignacion.cpp -o simulador -lpthread


Para realizar una nueva simulación, ejecutar nuevamente ./simulador.


## Parámetros de entrada


El programa solicita los siguientes parámetros:


| Parámetro | Descripción |
| --- | --- |
| Tamaño del disco (MB) | Capacidad total del disco simulado. |
| Tamaño del bloque (KB) | Tamaño de cada bloque del disco. |
| Mecanismo de asignación | 1: Contigua, 2: Enlazada, 3: Indexada. |
| Tamaño mínimo de archivo (KB) | Límite inferior del tamaño de los archivos generados. |
| Tamaño máximo de archivo (KB) | Límite superior del tamaño de los archivos generados. |


Se valida que los datos ingresados sean enteros, que los tamaños sean positivos, que el mecanismo seleccionado sea válido, que el tamaño máximo de archivo sea mayor o igual al mínimo y que el disco pueda contener al menos un bloque completo.


El tamaño del disco se convierte de MB a KB. Si existe espacio sobrante que no alcanza a formar un bloque completo, este se informa y no se utiliza durante la asignación.


## Funcionamiento del programa


El disco se representa mediante bloques que pueden encontrarse libres u ocupados.


Cada dos segundos se intenta crear un archivo cuyo tamaño se genera aleatoriamente dentro del rango ingresado. Para cada archivo creado se muestra su identificador, tamaño, bloques asignados, cantidad de archivos almacenados y bloques libres restantes.


A partir de los primeros 30 segundos de simulación, cada cinco segundos se realizan dos eventos:


Se elimina un archivo seleccionado aleatoriamente, liberando todos sus bloques de datos e índice, según corresponda.
Se selecciona un archivo aleatorio y se simula el acceso a una posición lógica dentro de este, mostrando su ubicación física y la cantidad de accesos necesarios.
Cuando coinciden los eventos, se realiza primero la creación, luego la eliminación y finalmente el acceso. Si la creación falla, la simulación termina inmediatamente.


## Mecanismos de asignación


### Asignación contigua


Busca el primer conjunto de bloques libres consecutivos que permita almacenar el archivo.


Para acceder a una posición lógica, se calcula directamente el bloque físico correspondiente a partir del bloque inicial del archivo. Por lo tanto, se considera un acceso al disco.


Este mecanismo puede verse afectado por la fragmentación externa.


### Asignación enlazada


Permite almacenar un archivo en bloques que no necesariamente son consecutivos.


Se reservan 8 bytes de cada bloque para representar el puntero al siguiente bloque, reduciendo su capacidad útil de almacenamiento.


Para acceder a una posición lógica, se simula el recorrido de los bloques desde el inicio del archivo hasta alcanzar el bloque solicitado. La cantidad de accesos corresponde al número de bloques recorridos.


### Asignación indexada


Utiliza bloques índice que almacenan referencias a los bloques de datos de cada archivo.


Cada referencia ocupa 8 bytes. La cantidad de referencias que puede almacenar un bloque índice depende del tamaño de los bloques del disco.


Cuando un bloque índice no es suficiente, se reservan bloques índice adicionales.


Para acceder a una posición lógica se considera un acceso al bloque índice correspondiente y otro al bloque de datos, obteniendo un total de dos accesos.


## Fragmentación externa


Después de cada creación y eliminación exitosa se calcula y muestra el porcentaje de fragmentación externa del disco mediante la siguiente expresión:


Fragmentación externa (%) = (1 - mayor tramo libre consecutivo / total de bloques libres) * 100


Si no existen bloques libres, se considera una fragmentación externa del 0 % por convención.


Esta medida se registra para los tres mecanismos, aunque solamente la asignación contigua requiere que los bloques sean consecutivos.


## Término de la simulación


La simulación finaliza cuando no es posible asignar un nuevo archivo debido a alguna de las siguientes condiciones:


Espacio insuficiente: la cantidad de bloques libres no permite almacenar el archivo, considerando los bloques de datos y el espacio requerido por punteros o índices.
Fragmentación externa: existen suficientes bloques libres, pero no se encuentran de forma consecutiva para realizar una asignación contigua.
El programa muestra el tamaño del archivo solicitado, los bloques libres restantes y el motivo de término.


## Estadísticas finales


Al finalizar la simulación se muestran las siguientes estadísticas:


Cantidad total de bloques.
Cantidad de bloques ocupados y libres.
Porcentaje de utilización del disco.
Cantidad de archivos creados.
Cantidad de archivos eliminados.
Cantidad de archivos activos.
Porcentaje de fragmentación externa.
Cantidad de solicitudes de acceso realizadas.
Total de accesos al disco.
Promedio de accesos necesarios por solicitud.
La utilización del disco se calcula considerando los bloques completos disponibles, incluyendo los bloques utilizados para índices.


El promedio de accesos se obtiene dividiendo el total de accesos al disco por la cantidad de solicitudes realizadas. Si no se realizó ninguna solicitud, se informa un promedio de 0.


## Estructura del proyecto y funciones implementadas


| Archivo | Funcionalidad |
| --- | --- |
| main.cpp | Lectura y validación de parámetros, creación aleatoria de archivos, control de eventos periódicos, eliminación, acceso lógico y estadísticas finales. |
| disco/disco.h | Definición de la estructura Disco y declaración de las funciones de administración del disco. |
| disco/disco.cpp | Implementación de iniciarDisco, contarBloquesLibres, mayorEspacioLibre y calcularFragmentacion. |
| asignacion/asignacion.h | Definición de la estructura Archivo y declaración de los mecanismos de asignación. |
| asignacion/asignacion.cpp | Implementación de asignarContigua, asignarEnlazada y asignarIndexada. |
| Makefile | Automatización de la compilación y limpieza del ejecutable. |


## Decisiones de diseño


### 1. Representación del disco y los archivos


Se decidió representar el disco mediante un vector<char>, utilizando el valor 0 para los bloques libres y 1 para los ocupados. Esto permite simular el almacenamiento sin guardar datos reales y utilizar menos memoria que un vector de enteros.


Cada archivo se representa mediante una estructura Archivo que almacena su identificador, tamaño y las ubicaciones físicas de sus bloques. Los bloques índice se mantienen en un vector separado para facilitar su identificación, contabilización y liberación.


### 2. Cálculos de tamaños y cantidad de bloques


Se utilizó long long para los cálculos relacionados con el tamaño del disco y la cantidad de bloques. Esto permite evitar desbordamientos de int al convertir el tamaño del disco de MB a KB.


Para determinar la cantidad de bloques necesarios se utiliza una división entera con redondeo hacia arriba, ya que los archivos pueden no ocupar exactamente un número entero de bloques.


Además, se comprueba que exista espacio suficiente antes de modificar el disco, evitando asignaciones parciales cuando no es posible almacenar un archivo.


### 3. Representación de punteros y bloques índice


Se decidió utilizar referencias de 8 bytes tanto en la asignación enlazada como en la indexada.


En la asignación enlazada se descuenta este espacio de la capacidad útil de cada bloque. En la indexada se calcula cuántas referencias pueden almacenarse en cada bloque índice, permitiendo reservar índices adicionales cuando sea necesario.


De esta manera se considera el espacio utilizado por las estructuras propias de cada mecanismo de asignación.


### 4. Control del tiempo mediante un único ciclo


Se utilizó un único ciclo de simulación junto con la biblioteca chrono para controlar la creación, eliminación y acceso a archivos.


Se eligió std::chrono::steady_clock porque permite medir el tiempo transcurrido sin verse afectado por modificaciones en la hora del sistema.


Cada evento mantiene su propio instante de próxima ejecución, permitiendo controlar las distintas periodicidades sin necesidad de utilizar múltiples hilos.


También se utiliza una pausa de 100 milisegundos entre iteraciones para evitar un consumo innecesario de CPU.


### 5. Representación de posiciones lógicas y costo de acceso


Las posiciones lógicas se representan en bytes, comenzando desde cero. Se genera una posición aleatoria dentro del tamaño del archivo y se determina el bloque lógico correspondiente mediante una división entera.


En la asignación enlazada se considera la capacidad útil de los bloques, descontando los 8 bytes reservados para los punteros.


Para contabilizar los accesos se decidió considerar:


Contigua: un acceso directo al bloque de datos.
Enlazada: un acceso por cada bloque recorrido.
Indexada: un acceso al bloque índice correspondiente y otro al bloque de datos.
Las consultas a los metadatos almacenados en memoria no se contabilizan como accesos al disco, debido a que se está realizando una simulación.


### 6. Fragmentación externa y estadísticas


Se decidió utilizar el mayor conjunto de bloques libres consecutivos para calcular la fragmentación externa y distinguir entre la falta de espacio y la imposibilidad de realizar una asignación contigua.


Además, se mantienen contadores independientes para los archivos eliminados, las solicitudes de acceso y los accesos realizados.


Se consideran los casos en que no existen bloques libres o no se realizaron solicitudes de acceso para evitar divisiones por cero.


## Pruebas realizadas


Durante el desarrollo se realizaron pruebas con los tres mecanismos de asignación, verificando la creación y eliminación de archivos, la ubicación física de los bloques, los costos de acceso y las estadísticas finales.


Algunas de las configuraciones utilizadas fueron:


| Prueba | Disco (MB) | Bloque (KB) | Mecanismo | Mínimo (KB) | Máximo (KB) |
| --- | ---: | ---: | ---: | ---: | ---: |
| Disco lleno sin accesos | 1 | 64 | 1 | 256 | 256 |
| Asignación contigua con eventos periódicos | 2 | 64 | 1 | 96 | 96 |
| Término por fragmentación externa | 2 | 64 | 1 | 32 | 128 |
| Acceso enlazado de varios bloques | 1 | 4 | 2 | 48 | 48 |
| Asignación con múltiples bloques índice | 4 | 1 | 3 | 240 | 240 |


Se comprobó correctamente el término por espacio insuficiente y por fragmentación externa, el recorrido de múltiples bloques en la asignación enlazada y la reserva, consulta, liberación y reutilización de múltiples bloques índice.


Los resultados pueden variar entre ejecuciones debido a la generación aleatoria de archivos, eliminaciones y posiciones lógicas.

Saludos al corrector y que tenga un buen cierre de semestre.
