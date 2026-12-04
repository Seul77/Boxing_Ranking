# Boxing Ranking

Una comisión de boxeo necesita clasificar, condicionar filtrar y analizar a los boxeadores registrados para programar emparejamientos justos sin revisar listas manuales. Estos se registran con:
- ID
- Nombre
- Categoría
- Peso
- Victorias
- Derrotas
- Knockouts

## SICT0302B: Toma decisiones 
### Selecciona un algoritmo de ordenamiento adecuado al problema
Para este proyecto se utiliza el algoritmo MergeSort para ordenar la lista de boxeadores según su efectividad de KO. Se eligió este algoritmo debido a su complejidad de O(n log n) en el mejor, promedio y peor caso para que se puedan procesar grandes volúmenes de datos en menor tiempo.
Archivo Datos.txt hecho con IA, para tener un mayor número de datos.

### Selecciona una estructura de datos adecuada al problema
Se utiliza una linked list porque el registro de boxeadores crece y se reduce mientras corre el programa. Así, no se define un tamaño fijo del registro; pero gracias a esto, cuando el usuario quiera acceder a un dato por posicion será de complejidad O(n).

## SICT0301B: Evalúa los componentes
### Análisis de complejidad de algoritmos y componentes
- Linked List:
  - get: O(n) por el recorrido secuencial desde head.
  - add: O(n) ya que recorre los nodos hasta encontrar el último enlace.
  - remove: O(n) en el peor caso para colocarse en el nodo previo.
  - addFirst: O(1), ya que solo cambia el head.
  - contains: O(n), porque va recorriendo cada uno de los nodos.
  - clear y constructor copia: O(n), ya que igualmente visitan cada nodo.
  - length y empty: O(1).

- MergeSort:
  - O(n log n) utilizando un arreglo auxiliar para hacer el merge.

- leerBoxeadores: O(n), ya que se tiene un while que lee cada linea de Datos.txt.
- guardarBoxeadores: O(n), porque tiene un ciclo for lineal para cada cada boxeador.
- buscarBoxeador / existeId: O(n), ya que se tiene un ciclo for para buscar el id de cada boxeador.
- filtrarPorCategoria: O(n), ya que se tiene un ciclo for para buscar la categoria de cada boxeador.
- opcionRanking: O(2n), ya que se hace uso de un for para crear un vector temporal con todos los boxeadores y otro para mostrar la informacion de cada uno, ya ordenados por el MergeSort.
- add (menú): O(n), ya que existeId es O(n) y hace uso de esa funcion para agregar el ID del boxeador.
- remove (menú): O(n), ya que la busqueda del boxeador que desea ser eliminado se hace con un ciclo for para obtener su ID.

- Hash:
  - O(n) en su peor caso si hay muchas colisiones. En este proyecto, se crea una tabla hash con pocos valores, entonces no afectará tanto el O(n).
  - Se usa el sondeo lineal en casi de colisiones, es decir, si la casilla i está ocupada, el algoritmo revisa la siguiente casilla con i + 1 % tamaño. Si se llena, debe ser vaciada completamente.

Complejidad final del programa: O(2n).

## SICT0303B: Implementa acciones científicas 
### Consultas, Lectura y Escritura
- Consulta: Las opciones 1, 2 y 3 del menú (ordenar boxeadores por % de KO, buscar por ID, y filtrar por categoría)
- Lectura de archivos: leerBoxeadores carga los datos de Datos.txt a la linked list.
- Escritura de archivos: Las opciones 4, 5 y 6 del menú (agregar boxeador, eliminar boxeador, y guardar cambios). Cabe destacar que si el usuario no guarda los cambios antes de cerrar el programa, en Datos.txt no se reescribirá ningún dato ni se guardará ninguún cambio. 

## SEG0701: Cultura digital
El programa optimiza la toma de decisiones dentro de una comisión de boxeo al automatizar el proceso de selección de rivales y nos permite prevenir combates desproporcionados y ahorrar tiempo operativo.
