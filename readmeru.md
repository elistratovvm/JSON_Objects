Задание:
Разработать небольшой проект на Unreal Engine (версия 5.x), где игрок может взаимодействовать с объектами на сцене, изменяя их состояния. Состояния объектов должны отображаться в UI. По завершении сессии игрок должен иметь возможность сохранить новые состояния объектов в JSON-файл.

Требования к коду:
-	Чистый и модульный код на C++.
-	Использование UObject и AActor для объектов.
-	Для работы с JSON – JsonUtilities или сторонняя библиотека (например, nlohmann/json).
-	Для UI – UMG (Unreal Motion Graphics).
-	Соответствие паттерну MVC.

3.	Краткое описание архитектуры:

Архитектура MVC реализована следующим образом:
Model:		Реализован через компонент UObjectFromJsonModel класса AObjectFromJson.
View:		Реализован через UI классы (UUserWidget WB_UI, WB_JsonObjectInfo и WB_Exit) и компоненты UStaticMeshComponent ObjectMesh и UMaterialInstanceDynamic MeshInstance класса AObjectFromJson.
Controller: Реализован через остальные классы и компоненты.