Task:
Develop small project on Unreal Engine (version 5.x), where player can interact with objects on scene, changing their states. The states of objects should be displayed in  UI. At the end of  session,  player should be able to save new states of objects to JSON file.

Code requirements:
-	Clean and modular code in C++.
-	Using UObject and AActor for objects.
-	For working with JSON - JsonUtilities or a third-party library (for example, nlohmann/json).
-	For UI - UMG (Unreal Motion Graphics).
-	Compliance with the MVC pattern.

3. Brief description of the architecture:

The MVC architecture is implemented as:
Model:		Implemented through the UObjectFromJsonModel component of the AObjectFromJson class.
View: 		Implemented through UI classes (UUserWidget WB_UI, WB_JsonObjectInfo and WB_Exit) and components UStaticMeshComponent ObjectMesh and UMaterialInstanceDynamic MeshInstance of class AObjectFromJson.
Controller:	Implemented through other classes and components.