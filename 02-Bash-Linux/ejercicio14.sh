#!/bin/bash

# Verificar argumentos
if [ "$#" -ne 2 ]; then
    echo "Uso: ./ejercicio14.sh bitcoin 0.5"
    exit 1
fi

MONEDA=$(echo "$1" | tr '[:upper:]' '[:lower:]')
CANTIDAD=$2

# Validar criptomoneda
case "$MONEDA" in
    bitcoin|ethereum)
        ;;
    *)
        echo "Error: utilice bitcoin o ethereum."
        exit 1
        ;;
esac

# Validar cantidad
if ! [[ "$CANTIDAD" =~ ^[0-9]+([.][0-9]+)?$ ]] || [ "$CANTIDAD" = "0" ]; then
    echo "Error: introduzca una cantidad numerica positiva."
    exit 1
fi

ANTERIOR=""

echo "=================================="
echo " MONITOREO DE CRIPTOMONEDAS"
echo "=================================="
echo "Moneda: $MONEDA"
echo "Cantidad: $CANTIDAD"
echo "Presione Ctrl+C para finalizar."
echo "=================================="

while true
do

    # Consultar API CoinGecko
    RESPUESTA=$(curl -s --fail \
    "https://api.coingecko.com/api/v3/simple/price?ids=$MONEDA&vs_currencies=usd")

    if [ $? -ne 0 ] || [ -z "$RESPUESTA" ]; then
        echo "Error al consultar la API."
        sleep 10
        continue
    fi

    # Extraer precio
    PRECIO=$(echo "$RESPUESTA" | jq -r ".${MONEDA}.usd")

    if ! [[ "$PRECIO" =~ ^[0-9]+([.][0-9]+)?$ ]]; then
        echo "No se pudo obtener el precio."
        sleep 10
        continue
    fi

    # Calcular valor total
    VALOR=$(awk -v c="$CANTIDAD" -v p="$PRECIO" \
    'BEGIN {printf "%.2f", c*p}')

    echo ""
    echo "Fecha: $(date '+%d/%m/%Y %H:%M:%S')"
    echo "Moneda: $MONEDA"
    echo "Precio actual: $PRECIO USD"
    echo "Valor de tu cantidad: $VALOR USD"

    # Comparar con precio anterior
    if [ -n "$ANTERIOR" ]; then

        COMPARACION=$(awk -v a="$PRECIO" -v b="$ANTERIOR" \
        'BEGIN {if(a>b) print 1; else if(a<b) print -1; else print 0}')

        if [ "$COMPARACION" -eq 1 ]; then
            echo -e "\033[32mEl precio SUBIO.\033[0m"

        elif [ "$COMPARACION" -eq -1 ]; then
            echo -e "\033[31mEl precio BAJO.\033[0m"

        else
            echo "El precio se mantuvo igual."
        fi

    else
        echo "Primera lectura del precio."
    fi

    ANTERIOR=$PRECIO

    echo "----------------------------------"

    sleep 10

done
