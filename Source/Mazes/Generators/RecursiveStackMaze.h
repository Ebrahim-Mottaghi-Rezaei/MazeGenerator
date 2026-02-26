// Copyright (c) Raja Haris Nauman. All Rights Reserved.
// Original implementation: Raja Haris Nauman
// UE5.x compatibility updates and maintenance: Ebrahim Mottaghi Rezaei
// https://www.linkedin.com/in/ebrahim-mr/

#pragma once

#include <stack>
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RecursiveStackMaze.generated.h"

class UHierarchicalInstancedStaticMeshComponent;

UCLASS()
class MAZES_API ARecursiveStackMaze : public AActor {
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ARecursiveStackMaze();

	UFUNCTION( BlueprintCallable, CallInEditor, Category = "Maze" )
	void GenerateMaze();

	UFUNCTION( BlueprintCallable, CallInEditor, Category = "Maze" )
	void ClearFloor();

	void ClearStack();

	void RecursiveBackTracker();

protected:
	// Instanced static mesh component for tiles
	UPROPERTY( BlueprintReadOnly, VisibleDefaultsOnly, Category = "Maze" )
	UHierarchicalInstancedStaticMeshComponent* FloorComponent;
	// Instanced static mesh component for walls
	UPROPERTY( BlueprintReadOnly, VisibleDefaultsOnly, Category = "Maze" )
	UHierarchicalInstancedStaticMeshComponent* WallsComponent;
	// Width of maze
	UPROPERTY( BlueprintReadWrite, EditAnywhere, Category = "Maze", meta = (MinClamp = "5", UIMin = "5") )
	int MaxWidth;
	// Height of maze
	UPROPERTY( BlueprintReadWrite, EditAnywhere, Category = "Maze", meta = (MinClamp = "5", UIMin = "5") )
	int MaxHeight;
	// size of each cell
	UPROPERTY( BlueprintReadWrite, EditAnywhere, Category = "Maze", meta = (ClampMin = "10.0", UIMin = "10.0") )
	float TileSize;

	// Maze Array (later replace by a custom type)
	TArray<int> Maze;

	// Visited cell count
	int VisitedCellCount;

	// Stack for keeping history so we can backtrack
	std::stack<std::pair<int, int>> HistoryStack;

	void AddWallInstance(FTransform Transform, bool bWorldSpace = false);

	// Determines which state the maze cell is in
	enum {
		CELL_PATH_N = 0x01,
		CELL_PATH_E = 0x02,
		CELL_PATH_S = 0x04,
		CELL_PATH_W = 0x08,
		CELL_VISITED = 0x10,
	};
};
