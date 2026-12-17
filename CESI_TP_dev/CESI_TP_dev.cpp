#include "GameManager.h"

#include "Display.h"
#include "GameManager.h"

#include <string>
#include <vector>

int main()
{
    GameManager gameManager;
	const std::vector<std::string> modes = { "Local", "Host", "Join" };
	const std::string mode = Display::AskChoice("Choisis un mode de jeu :", modes);

	if (mode == "Local")
	{
		gameManager.init();
		gameManager.Run();
	}
	else if (mode == "Host")
	{
		gameManager.init();
		gameManager.RunHost();
	}
	else if (mode == "Join")
	{
		const std::string address = Display::AskString("Adresse IPv4 de l'hote :");
		gameManager.RunClient(address);
	}

	return 0;
}
