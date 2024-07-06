# 4.9.5. Descomposición y mapeo en OpenMP (schedule)

## Ejemplo 38. Mapeo en tiempo de ejecución en OpenMP [runtime_schedule]

Cree una versión reducida de Ejemplo 37 que escoja el tipo de mapeo (scheduling) en tiempo de ejecución con la variable ambiente OMP_SCHEDULE. Por ejemplo:

```bash
$ OMP_SCHEDULE=static bin/runtime_schedule 3 10
runtime    0 0 0 0 1 1 1 2 2 2

$ OMP_SCHEDULE=static,1 bin/runtime_schedule 3 10
runtime    0 1 2 0 1 2 0 1 2 0
```

Extraido literalmente de: <http://jeisson.work/concurrente/2022b/material/>
