// Copyright (c) Raja Haris Nauman. All Rights Reserved.
// Original implementation: Raja Haris Nauman
// UE5.x compatibility updates and maintenance: Ebrahim Mottaghi Rezaei
// https://www.linkedin.com/in/ebrahim-mr/

#include "RecursiveStackMaze.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"

// Sets default values
ARecursiveStackMaze::ARecursiveStackMaze() : MaxWidth( 5 ), MaxHeight( 5 ), TileSize( 100.0f ), VisitedCellCount( 0 ) {
	PrimaryActorTick.bCanEverTick          = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

	FloorComponent = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>( TEXT( "Floor" ) );
	WallsComponent = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>( TEXT( "Walls" ) );

	FloorComponent->SetupAttachment( RootComponent );
	WallsComponent->SetupAttachment( FloorComponent );

	FloorComponent->SetComponentTickEnabled( false );
	WallsComponent->SetComponentTickEnabled( false );
}

void ARecursiveStackMaze::GenerateMaze() {
	// Empty the stack And Array
	ClearStack();
	Maze.Empty();

	// Clear all the instances
	FloorComponent->ClearInstances();
	WallsComponent->ClearInstances();

	// Sets the size of array and zero it out
	Maze.SetNumZeroed( MaxWidth * MaxHeight, true );
	// Add the first tile to the history list
	HistoryStack.push( std::make_pair( 0, 0 ) );
	// Mark it as visited
	Maze[0]          = CELL_VISITED;
	VisitedCellCount = 1;

	RecursiveBackTracker();

	// Reset the visited bit to 0
	for ( int i = 0; i < Maze.Num(); i++ )
		Maze[i] = Maze[i] & ~0b10000;

	// Place Tiles
	for ( int x = 0; x < MaxWidth; x++ )
		for ( int y = 0; y < MaxHeight; y++ ) {
			auto GetNeighborViaOffset = [&](int a, int b) -> int {
				return (y + b) * MaxWidth + (x + a);
			};

			if ( Maze[y * MaxWidth + x] & CELL_VISITED ) {
				GLog->Log( "Cell is already Visited!" );
			}

			// Add tile meshes
			FVector TilePosition = FVector( y * TileSize, x * TileSize, 0.0f );
#if  ENGINE_MAJOR_VERSION < 5
			FloorComponent->AddInstance( FTransform( FRotator::ZeroRotator, TilePosition, FVector::OneVector ) );
#else
			FloorComponent->AddInstance( FTransform( FRotator::ZeroRotator, TilePosition, FVector::OneVector ), false );
#endif

			// Add walls to the maze depending upon if there does not exist a path between nodes
			if ( (Maze[y * MaxWidth + x] & CELL_PATH_N) == 0 && y < MaxHeight - 1 && (Maze[GetNeighborViaOffset( 0, 1 )] & CELL_VISITED) == 0 ) {
				FRotator WallRotation = FRotator( 0.0f, 90.0f, 0.0f );
				FVector WallLocation  = FVector( y * TileSize + TileSize, x * TileSize, 0.0f );
				AddWallInstance( FTransform( WallRotation, WallLocation, FVector::OneVector ) );
			}
			if ( (Maze[y * MaxWidth + x] & CELL_PATH_S) == 0 && y > 0 && (Maze[GetNeighborViaOffset( 0, -1 )] & CELL_VISITED) == 0 ) {
				FRotator WallRotation = FRotator( 0.0f, 90.0f, 0.0f );
				FVector WallLocation  = FVector( y * TileSize - TileSize, x * TileSize, 0.0f );
				AddWallInstance( FTransform( WallRotation, WallLocation, FVector::OneVector ) );
			}
			if ( (Maze[y * MaxWidth + x] & CELL_PATH_E) == 0 && x < MaxWidth - 1 && (Maze[GetNeighborViaOffset( 1, 0 )] & CELL_VISITED) == 0 ) {
				FRotator WallRotation = FRotator( 0.0f, 0.0f, 0.0f );
				FVector WallLocation  = FVector( y * TileSize, x * TileSize + TileSize, 0.0f );
				AddWallInstance( FTransform( WallRotation, WallLocation, FVector::OneVector ) );
			}
			if ( (Maze[y * MaxWidth + x] & CELL_PATH_W) == 0 && x > 0 && (Maze[GetNeighborViaOffset( -1, 0 )] & CELL_VISITED) == 0 ) {
				FRotator WallRotation = FRotator( 0.0f, 0.0f, 0.0f );
				FVector WallLocation  = FVector( y * TileSize, x * TileSize - TileSize, 0.0f );
				AddWallInstance( FTransform( WallRotation, WallLocation, FVector::OneVector ) );
			}

			Maze[y * MaxWidth + x] |= CELL_VISITED;

			// Add walls to the corners
			if ( x == 0 ) {
				FRotator WallRotation = FRotator( 0.0f, 0.0f, 0.0f );
				FVector WallLocation  = FVector( y * TileSize, x * TileSize, 0.0f );
				AddWallInstance( FTransform( WallRotation, WallLocation, FVector::OneVector ) );
			} else if ( y == 0 ) {
				FRotator WallRotation = FRotator( 0.0f, -90.0f, 0.0f );
				FVector WallLocation  = FVector( y * TileSize, x * TileSize + TileSize, 0.0f );
				AddWallInstance( FTransform( WallRotation, WallLocation, FVector::OneVector ) );
			}

			if ( x == MaxWidth - 1 ) {
				FRotator WallRotation = FRotator( 0.0f, 0.0f, 0.0f );
				FVector WallLocation  = FVector( y * TileSize, x * TileSize + TileSize, 0.0f );
				AddWallInstance( FTransform( WallRotation, WallLocation, FVector::OneVector ) );
			}
			if ( y == MaxHeight - 1 ) {
				FRotator WallRotation = FRotator( 0.0f, 90.0f, 0.0f );
				FVector WallLocation  = FVector( y * TileSize + TileSize, x * TileSize - 0.0f, 0.0f );
				AddWallInstance( FTransform( WallRotation, WallLocation, FVector::OneVector ) );
			}
		}
}

void ARecursiveStackMaze::ClearFloor() {
	FloorComponent->ClearInstances();
}

void ARecursiveStackMaze::ClearStack() {
	while ( !HistoryStack.empty() ) {
		HistoryStack.pop();
	}
}

void ARecursiveStackMaze::RecursiveBackTracker() {
	while ( VisitedCellCount < MaxWidth * MaxHeight ) {
		// Lambda for offset calculation
		auto Offset = [&](int x, int y) {
			// y * Width + x
			return (HistoryStack.top().second + y) * MaxWidth + (HistoryStack.top().first + x);
		};

		// Create a set of unvisited neighbors
		TArray<int> Neighbors;

		// check North Neighbor
		if ( HistoryStack.top().second < MaxHeight - 1 ) {
			// Check if the node is unvisited
			if ( (Maze[Offset( 0, 1 )] & CELL_VISITED) == 0 ) {
				// Add it to the list
				Neighbors.Add( 0 );
			}
		}
		// Check South Neighbor
		if ( (HistoryStack.top().second > 0) ) {
			if ( (Maze[Offset( 0, -1 )] & CELL_VISITED) == 0 )
				Neighbors.Add( 1 );
		}
		// Check East Neighbor
		if ( (HistoryStack.top().first < MaxWidth - 1) ) {
			if ( (Maze[Offset( 1, 0 )] & CELL_VISITED) == 0 )
				Neighbors.Add( 2 );
		}
		// Check West Neighbor
		if ( (HistoryStack.top().first > 0) ) {
			if ( (Maze[Offset( -1, 0 )] & CELL_VISITED) == 0 )
				Neighbors.Add( 3 );
		}

		// Check if there are Neighbors
		if ( !Neighbors.Num() == 0 ) {
			int NextDirection = Neighbors[FMath::Rand() % Neighbors.Num()];

			// Draw paths
			switch ( NextDirection ) {
				case 0: // North
					Maze[Offset( 0, 0 )] |= CELL_PATH_N; // Current Cell points to the north
					Maze[Offset( 0, 1 )] |= CELL_PATH_S; // the northern cell points to the south
					HistoryStack.push( std::make_pair( HistoryStack.top().first + 0, HistoryStack.top().second + 1 ) ); // Push the northern neighbor into the history stack
					break;
				case 1: // South
					Maze[Offset( 0, 0 )] |= CELL_PATH_S;
					Maze[Offset( 0, -1 )] |= CELL_PATH_N;
					HistoryStack.push( std::make_pair( HistoryStack.top().first + 0, HistoryStack.top().second - 1 ) );
					break;
				case 2: // East
					Maze[Offset( 0, 0 )] |= CELL_PATH_E;
					Maze[Offset( 1, 0 )] |= CELL_PATH_W;
					HistoryStack.push( std::make_pair( HistoryStack.top().first + 1, HistoryStack.top().second + 0 ) );
					break;
				case 3: // West
					Maze[Offset( 0, 0 )] |= CELL_PATH_W;
					Maze[Offset( -1, 0 )] |= CELL_PATH_E;
					HistoryStack.push( std::make_pair( HistoryStack.top().first - 1, HistoryStack.top().second + 0 ) );
					break;
				default: UE_LOG( LogTemp, Error, TEXT("Something Went Wrong In the Next Direction Int.") );
					break;
			}

			Maze[Offset( 0, 0 )] |= CELL_VISITED;
			VisitedCellCount++;
		} else {
			// Back-track
			HistoryStack.pop();
		}
	}
}

void ARecursiveStackMaze::AddWallInstance(FTransform Transform, bool bWorldSpace) {
#if  ENGINE_MAJOR_VERSION < 5
	bWorldSpace ? WallsComponent->AddInstanceWorldSpace( Transform ) : WallsComponent->AddInstance( Transform );
#else
	WallsComponent->AddInstance( Transform, bWorldSpace );
#endif
}
