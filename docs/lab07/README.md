# ЛР 7. Контейнеры, алгоритмы и лямбда-функции

Электронный деканат (автоматизированная система записи студентов на учебные курсы). Автор: Шакалов Д.М., ПИ-51.

## C++ (папка `cpp`)

Сборка и запуск (g++ 13 и новее, из папки `cpp`):

```
g++ -std=c++20 -Wall -Wextra src/*.cpp -o app
chcp 65001
./app
```

## Java (папка `java`)

Сборка и запуск (JDK 17 и новее, из папки `java`):

```
javac -encoding UTF-8 -d out src/deanery/*.java
java -Dfile.encoding=UTF-8 -cp out deanery.Main
```
