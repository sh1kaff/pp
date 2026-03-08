# $1 - количество потоков
# $2 - размер матрицы

if [ ! -d ".venv" ]; then
    echo "Нет .venv, создаем..."
    python -m venv .venv
    echo -e "\n"
fi

echo -e "Активируем окружение..."
source .venv/bin/activate

echo -e "\nУстанавливаем зависимости..."
python -m pip install -r requirements.txt

echo -e "\nГенерируем матрицы..."
python gen.py ${2:-100}

echo -e "\nКомпилируем C++ код..."
g++ -O3 -fopenmp main.cpp -o matrix_mult

echo -e "\nПеремножаем матрицы..."
./matrix_mult matrix_a.txt matrix_b.txt res.txt ${1:-1}

echo -e "\nПроверяем результат..."
python verify.py matrix_a.txt matrix_b.txt res.txt

echo -e "\nОчищаем результаты..."
rm matrix_a.txt matrix_b.txt res.txt matrix_mult
