# network-data-viewer

## Источник данных
JSONPlaceholder — реальный REST API
https://jsonplaceholder.typicode.com/posts

## Архитектура
```
UI
 └── Presentation (View)
       └── Domain
             └── Data (Repository)
                   ├── ApiClient
                   └── Cache
```

 - UI — только отображение
 - Presentation (View) — логика загрузки / состояния
 - Data (Repository) — выбор: кеш или сеть
 - Cache — минимизация сетевых запросов
 - ApiClient — изолированная работа с сетью

## Структура проекта
```
network-data-viewer
 ├── CMakeLists.txt
 ├── main.cpp
 ├── ui/
 │    └── MainWindow.h / cpp
 ├── presentation/
 │    ├── PostViewModel.h / cpp
 │    └── PostTableModel.h / cpp
 ├── domain/
 │    └── Post.h
 └── data/
      ├── ApiClient.h / cpp
      ├── PostRepository.h / cpp
      └── Cache.h / cpp
```
