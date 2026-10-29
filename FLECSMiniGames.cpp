// FLECSMiniGames.cpp : Defines the entry point for the application.
//

#include "FLECSMiniGames.h"
#include "Components.h"

using namespace Components; 

int main()
{
	flecs::world Ecs; 

	auto a = Ecs.entity("Hello World"); 

	std::cout << a.is_alive() << std::endl; 

	a.set<Position>({ 1, 1 })
		.set<Velocity>({ 5,5 })
		.set<Health>({ 100 });

	auto q = Ecs.query_builder<Position, Velocity>()
		.term_at(1).parent().cascade()
		.build(); 

	Ecs.component<Gravity>().add(flecs::Singleton)
		.set<Gravity>({ 9.41 }); 


	const Gravity& g = Ecs.get<Gravity>(); // get the gravity component pointer to print the value of gravity. 
	
	std::cout << g.g << std::endl; // 9.41 const, singleton 

/*	auto err = Ecs.entity("err")
		.set<Gravity>({ 2.42 }); // err, Singleton component must be set by itself. */

	Ecs.set<Gravity>({ 5.51 });


	std::cout << g.g << std::endl; // 5.51 const, singleton, again. 


	a.destruct(); 

	std::cout << a.is_alive() << std::endl; 

	return 0; 


}
