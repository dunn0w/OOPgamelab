#include "application.h"

int main(int argc, char** argv) {
	Application app;
	if (argc > 1 && std::string(argv[1]) == "--custom") app.run<true>();
	else app.run<false>();
}
