
# Ejercicio 10: Instalación y configuración de herramientas en Bash Linux

## Objetivo
Instalar y configurar Zsh, Powerlevel10K, Neovim y herramientas complementarias en Ubuntu mediante WSL2.

## Herramientas instaladas

- Zsh: intérprete de comandos.
- Oh My Zsh: administrador de configuración de Zsh.
- Powerlevel10K: personalización de la terminal.
- Neovim: editor de texto.
- bat: visualización de archivos con resaltado de sintaxis.
- lsd: visualización de archivos y directorios.
- sudo: complemento para facilitar el uso de privilegios.
- zsh-syntax-highlighting: resaltado de comandos.
- zsh-autosuggestions: sugerencias automáticas.
- zsh-completions: autocompletado adicional.

## Configuración

Se instaló Oh My Zsh y Powerlevel10K.

Se modificó el archivo ~/.zshrc para configurar el tema:

ZSH_THEME="powerlevel10k/powerlevel10k"

También se habilitaron los siguientes plugins:

plugins=(git sudo zsh-autosuggestions zsh-completions zsh-syntax-highlighting)

Se ejecutó p10k configure para personalizar la apariencia de la terminal.

## Verificación

Se comprobaron las versiones de las herramientas:

- Zsh 5.9
- Neovim 0.11.6
- bat 0.25.0
- lsd 1.2.0

Se verificó la instalación de los complementos y el funcionamiento de las herramientas.

## Resultado

Se logró instalar y configurar correctamente el entorno de trabajo Bash Linux en Ubuntu mediante WSL2.
