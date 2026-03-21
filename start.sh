#!/bin/bash

set -e

echo "--- Настройка окружения ---"
if [ ! -d ".venv" ]; then
    python3 -m venv .venv
fi
source .venv/bin/activate

echo "Проверка зависимостей..."
# pip install numpy --quiet

# Проверка MPI
if ! command -v mpirun &> /dev/null
then
    echo "MPI не найден! Устанавливаем mpich..."
    sudo apt update && sudo apt install -y mpich
fi

echo "--- Запуск тестов ---"
python3 experiments.py