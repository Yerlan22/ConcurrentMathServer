# Diseño del Sistema
El sistema presentado está diseñado para manejar cálculos complejos a través de un flujo estructurado de datos. A continuación, se detalla el funcionamiento de cada componente del diagrama:

![Diseño 2](img/Disign2.png)

## Actor y Servidor
Los actores (usuarios) interactúan con el servidor mediante sockets. Cada solicitud recibida es encolada y manejada por un handler.
Los sockets son los puntos de entrada para las comunicaciones de red.

## Handlers
Los handlers procesan las solicitudes entrantes. Una vez procesadas, estas se distribuyen a través de un dispatcher.

## Router
El dispatcher recibe las solicitudes procesadas y las distribuye a las aplicaciones web correspondientes (PrimeWebApp o GoldbachWebApp) dependiendo del tipo de cálculo requerido.

## Http Server
El http server se encarga de manejar el estado del servidor, verifica que las solicitudes se cumplan, y se asegura de mantener la conexion con el actor(usuario) si su solicitud no ha sido completada, cuando se completen todas las solicitudes este se encarga de terminar la ejecucion de todos los hilos y todas las apps junto con el servidor.

## Aplicaciones Web (PrimeWebApp y GoldbachWebApp)
Estas aplicaciones manejan solicitudes específicas: PrimeWebApp para cálculos de números primos y GoldbachWebApp para cálculos relacionados con la conjetura de Goldbach.
Cada aplicación tiene su propia cola de solicitudes y cola de salida la cual va a ser usada por las calculadoras.

## Calculadoras (PrimeCalculator y GoldbachCalculator)

Cada aplicación web encola las solicitudes en sus respectivas calculadoras. Estas calculadoras realizan los cálculos necesarios.Las respuestas generadas por las calculadoras se encolan en una cola común para ser recogidas posteriormente.

## Empaquetador

El packer toma las respuestas de todas las calculadoras, en caso de que las respuestas sean para el mismo usuario las junta en un solo paquete de respuesta. Este paquete combinado es encolado para ser enviado de vuelta al dispatcher.

## Dispatcher Final

El dispatcher final toma el paquete de respuestas combinado y lo envía al actor (usuario) que hizo la solicitud original, se enviara a la respectiva instancia que llamo el actor.

## ¿Cómo funciona?
El actor(usuario) envía un request, estos activan el server y el server recibe los request que son puestos en un socket para que los hanlers procesen las solicitudes y sean enviadas a router.
Una vez las solicitudes en router, dependeiendo de su "llave", estas sabran si son solicitudes de PrimeWebApp y GoldbachWebApp, las que son encargadas de procesar la solicitud y extraer los datos necesarios para el procesamiento y realizacion de las operaciones necesarias. Cuando estos elemenos se extrayeron, se envían a una cola junto con el paquete del request y los numeros necesarios, estos llegan a los Calculadores, los cuales hacen las operaciones y ponen las respuestas en los una cola de salida que va al empaquetador, el cual revisa si la el request al que pertenece esa suma está completo, si es así lo envía a una cola de solicitudes completadas para que la reciba el despachador final, el cual se encargará de crear una respuesta y enviarle el resultado al usuario.

## Pruebas perf
### Primera entrega
 httperf --server localhost --port 2121 --uri /prime?number=123 --num-conns 200 --rate 50 --num-call 3 --timeout 1
httperf --timeout=1 --client=0/1 --server=localhost --port=2121 --uri=/prime?number=123 --rate=50 --send-buffer=4096 --recv-buffer=16384 --num-conns=200 --num-calls=3
httperf: warning: open file limit > FD_SETSIZE; limiting max. # of open files to FD_SETSIZE
Maximum connect burst length: 1

Total: connections 200 requests 600 replies 600 test-duration 3.981 s

Connection rate: 50.2 conn/s (19.9 ms/conn, <=1 concurrent connections)
Connection time [ms]: min 0.6 avg 0.8 max 1.4 median 0.5 stddev 0.1
Connection time [ms]: connect 0.0
Connection length [replies/conn]: 3.000

Request rate: 150.7 req/s (6.6 ms/req)
Request size [B]: 78.0

Reply rate [replies/s]: min 0.0 avg 0.0 max 0.0 stddev 0.0 (0 samples)
Reply time [ms]: response 0.3 transfer 0.0
Reply size [B]: header 103.0 content 278.0 footer 0.0 (total 381.0)
Reply status: 1xx=0 2xx=600 3xx=0 4xx=0 5xx=0

CPU time [s]: user 0.81 system 3.17 (user 20.3% system 79.6% total 99.8%)
Net I/O: 67.6 KB/s (0.6*10^6 bps)

### Segunda entrega

httperf --server localhost --port 8080 --uri /fact?number=123 --num-conns 200 --rate 50 --num-call 3 --timeout 1
httperf --timeout=1 --client=0/1 --server=localhost --port=8080 --uri=/fact?number=123 --rate=50 --send-buffer=4096 --recv-buffer=16384 --num-conns=200 --num-calls=3
httperf: warning: open file limit > FD_SETSIZE; limiting max. # of open files to FD_SETSIZE
Maximum connect burst length: 1

Total: connections 200 requests 600 replies 600 test-duration 3.981 s

Connection rate: 50.2 conn/s (19.9 ms/conn, <=2 concurrent connections)
Connection time [ms]: min 0.7 avg 1.4 max 28.9 median 0.5 stddev 2.3
Connection time [ms]: connect 0.0
Connection length [replies/conn]: 3.000

Request rate: 150.7 req/s (6.6 ms/req)
Request size [B]: 77.0

Reply rate [replies/s]: min 0.0 avg 0.0 max 0.0 stddev 0.0 (0 samples)
Reply time [ms]: response 0.5 transfer 0.0
Reply size [B]: header 112.0 content 277.0 footer 0.0 (total 389.0)
Reply status: 1xx=0 2xx=0 3xx=0 4xx=600 5xx=0

CPU time [s]: user 0.88 system 3.10 (user 22.1% system 77.8% total 100.0%)
Net I/O: 68.6 KB/s (0.6*10^6 bps)

![Diseño](Diseño.drawio(2).svg)
