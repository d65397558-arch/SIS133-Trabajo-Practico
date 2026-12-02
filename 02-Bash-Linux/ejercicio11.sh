#!/bin/bash

# 1. Crear los 3 grupos
sudo groupadd dev
sudo groupadd design
sudo groupadd IA

# 2. Crear usuarios del grupo 'dev'
sudo useradd -m -g dev juanx
sudo useradd -m -g dev maria12

# 3. Crear usuarios del grupo 'design' (robert0 tiene grupo secundario IA)
sudo useradd -m -g design -G IA robert0
sudo useradd -m -g design jose9
sudo useradd -m -g design arkan1

# 4. Crear usuarios del grupo 'IA' (hopeX tiene grupos secundarios dev y design)
sudo useradd -m -g IA -G dev,design hopeX
sudo useradd -m -g IA julia20
sudo useradd -m -g IA s4m
sudo useradd -m -g IA gr1c1a

# 5. Verificar que todos se crearon correctamente con sus grupos
echo "--- Verificación de usuarios y grupos ---"
for usuario in juanx maria12 robert0 jose9 arkan1 hopeX julia20 s4m gr1c1a; do
    id $usuario
done