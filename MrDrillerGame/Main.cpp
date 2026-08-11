#include <Engine/Engine.h>
#include <Level/Level.h>
#include <Level/DrillerLevel.h>

int main()
{
	Craft::Engine engine;
	//engine.AddNewLevel<StartLevel>();
	engine.AddNewLevel<DrillerLevel>();
	engine.Run();

}