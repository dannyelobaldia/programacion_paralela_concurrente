# 5.4. Comunicación punto a punto (send-receive)

## 5.4.1. Envío y recepción de escalares

Ejemplo 47. Control de concurrencia con comunicación punto a punto [send_recv_ord_sem]

Modifique el ejemplo Ejemplo 44 (hello) para que los procesos saluden en orden por su identificador (rank). Dado que la función de comunicación punto a punto MPI_Recv implica bloqueo, y la espera es el mecanismo fundamental del control de concurrencia, puede usarse para sincronizar procesos, junto con MPI_Send. La salida será siempre determinística, por ejemplo:

```bash
Hello from main thread of process 0 of 3 on a_host
Hello from main thread of process 1 of 3 on other_host
Hello from main thread of process 2 of 3 on a_host
```

Cada proceso debe escribir en la salida estándar su saludo. Controle la concurrencia de esta impresión con comunicación punto-a-punto simulando semáforos.

Extraido literalmente de: <http://jeisson.work/concurrente/2022b/material/>
