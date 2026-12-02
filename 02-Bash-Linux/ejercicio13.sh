#!/bin/bash

if [ -z "$1" ]; then
    read -p "Introduce la dirección IP o dominio a analizar: " IP
else
    IP=$1
fi

echo "Analizando TTL para $IP..."

TTL=$(ping -c 1 -W 3 "$IP" 2>/dev/null | grep -i "ttl=" | sed -E 's/.*ttl=([0-9]+).*/\1/i')

if [ -z "$TTL" ]; then
    echo "Error: No se recibió respuesta de $IP (host inalcanzable o bloquea ICMP)."
    exit 1
fi

echo "TTL detectado: $TTL"

if [ "$TTL" -le 64 ]; then
    echo "Sistema Operativo probable: Linux / Unix / macOS"
elif [ "$TTL" -le 128 ]; then
    echo "Sistema Operativo probable: Windows"
elif [ "$TTL" -le 255 ]; then
    echo "Sistema Operativo probable: Cisco IOS / Solaris / Dispositivo de red"
else
    echo "Sistema Operativo desconocido (TTL fuera de rango estándar)"
fi