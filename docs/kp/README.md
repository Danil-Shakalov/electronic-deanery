# Электронный деканат (курсовой проект)

Автоматизированная система записи студентов на учебные курсы. Автор: Шакалов Д.М., ПИ-51. Две реализации: C++20 и Java 17.

## C++ (папка `cpp`)

```
g++ -std=c++20 -Wall -Wextra src/*.cpp -o app
chcp 65001
./app
```

## Java (папка `java`)

```
javac -encoding UTF-8 -d out src/deanery/*.java
java -Dfile.encoding=UTF-8 -cp out deanery.Main
```
