
#!/bin/bash

ARCHIVO_LOG="alerta_ram.log"

echo "=================================="
echo "       MONITOR DE MEMORIA RAM"
echo "=================================="

while true
do
    PORCENTAJE=$(free | awk '/Mem:/ {printf "%.2f", (($2-$7)/$2)*100}')

    echo "RAM utilizada: $PORCENTAJE%"

    if awk -v p="$PORCENTAJE" 'BEGIN {exit !(p > 85)}'
    then
        echo "¡ALERTA! La memoria RAM supera el 85%"

        PROCESO=$(ps -eo uid=,pid=,comm=,%mem= --sort=-%mem | awk -v uid="$(id -u)" -v self="$$" '
        $1 == uid && $2 != self && $2 != 1 &&
        $3 !~ /^(systemd|init|bash|sh|zsh|code|node|sshd|dbus-daemon)$/ {
            print $2, $3
            exit
        }')

        if [ -n "$PROCESO" ]
        then
            PID=$(echo "$PROCESO" | awk '{print $1}')
            NOMBRE=$(echo "$PROCESO" | awk '{print $2}')

            FECHA=$(date '+%Y-%m-%d %H:%M:%S')

            echo "$FECHA | Proceso: $NOMBRE | PID: $PID" >> "$ARCHIVO_LOG"

            echo "Proceso detectado: $NOMBRE"
            echo "PID: $PID"

            read -r -t 5 -p "¿Desea finalizar este proceso? (s/n): " RESPUESTA || RESPUESTA=""

            if [[ "$RESPUESTA" =~ ^[sS]$ ]]
            then
                if kill -0 "$PID" 2>/dev/null; then
                    kill -9 "$PID" 2>/dev/null &&
                    echo "Proceso finalizado."
                fi
            else
                echo "Proceso conservado."
            fi
        else
            echo "No se encontraron procesos aptos para finalizar."
        fi
    else
        echo "Memoria RAM dentro de los limites normales."
    fi

    echo "----------------------------------"
    sleep 5
done
