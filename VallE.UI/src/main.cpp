#include <exception>
#include <iostream>

#include "App/Application.h"

int main()
{
	try
	{
		Application application;
		application.Run();
	}
	catch (const std::exception& error)
	{
		// The UI project is a console application, so the reason stays visible after the window closes.
		std::cerr << "Vall-E stopped: " << error.what() << '\n';
		return 1;
	}
	return 0;
}
