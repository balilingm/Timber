#include<sstream>
#include<SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include<iostream>

using namespace sf;

// Function declaration
void updateBranches(int seed);
const int NUM_BRANCHES = 6;
Sprite branches[NUM_BRANCHES];

// Where is the player/branch?
// Left or Right
enum class side { LEFT, RIGHT, NONE };
side branchPositions[NUM_BRANCHES];

int main()
{

	try
	{
		// Create a video mode object 
		VideoMode vm(1920, 1080);
		

		// Create and open a window for the game
		RenderWindow window(vm, "Timber!!!", Style::Fullscreen);

		// Create a texture to hold a graphic on the GPU 
		Texture textureBackground;

		// Load a graphic into the texture 
		textureBackground.loadFromFile("graphics/background.png");

		// Create a sprite 
		Sprite spriteBackground;

		// Attach the texture to the sprite 
		spriteBackground.setTexture(textureBackground);

		// Set the spriteBackground to cover the screen 
		spriteBackground.setPosition(0,0);

		// Make a tree sprite
		Texture textureTree;
		textureTree.loadFromFile("graphics/tree.png");		
		Sprite spriteTree;
		spriteTree.setTexture(textureTree);

		const float TREE_HORIZONTAL_POSITION = 810;
		const float TREE_VERTICAL_POSITION = 0;

		//spriteTree.setPosition(810, 0);
		spriteTree.setPosition(TREE_HORIZONTAL_POSITION, TREE_VERTICAL_POSITION);

		// Prepare the bee
		Texture textureBee;
		textureBee.loadFromFile("graphics/bee.png");
		Sprite spriteBee;
		spriteBee.setTexture(textureBee);
		spriteBee.setPosition(0, 800);

		// Is the bee currently moving?
		bool beeActive = false;
		// How fast can the bee fly
		float beeSpeed = 0.0f;


		// make 3 cloud sprites from 1 texture
		Texture textureCloud;
		// Load 1 new texture
		textureCloud.loadFromFile("graphics/cloud.png");
		
		// 3 New sprites with the same texture
		const int NUM_CLOUDS = 3;
		Sprite spriteClouds[NUM_CLOUDS];
		bool cloudsActive[NUM_CLOUDS];
		float cloudsSpeed[NUM_CLOUDS];

		for (int i = 0; i < NUM_CLOUDS; i++)
		{
			spriteClouds[i].setTexture(textureCloud);
			spriteClouds[i].setPosition(0, i * 150);
			cloudsActive[i] = false;
			cloudsSpeed[i] = 0;
		}

		//Sprite spriteCloud1;
		//Sprite spriteCloud2;
		//Sprite spriteCloud3;
		//spriteCloud1.setTexture(textureCloud);
		//spriteCloud2.setTexture(textureCloud);
		//spriteCloud3.setTexture(textureCloud);

		//// Position the clouds on the left of the screen
		//// at different heights
		//spriteCloud1.setPosition(0, 0);
		//spriteCloud2.setPosition(0, 250);
		//spriteCloud3.setPosition(0, 500);
		//// Are the clouds currently on screen?
		//bool cloud1Active = false;
		//bool cloud2Active = false;
		//bool cloud3Active = false;
		//
		//// How fast is each cloud?
		//float cloud1Speed = 0.0f;
		//float cloud2Speed = 0.0f;
		//float cloud3Speed = 0.0f;

		// Variables to control time itself
		Clock clock;

		// Time bar
		RectangleShape timeBar;
		float timeBarStartWidth = 400;
		float timeBarHeight = 80;
		timeBar.setSize(Vector2f(timeBarStartWidth, timeBarHeight));
		timeBar.setFillColor(Color::Red);
		timeBar.setPosition((1920 / 2) - timeBarStartWidth / 2, 980);
		Time gameTimeTotal;
		float timeRemaining = 6.0f;
		float timeBarWidthPerSecond = timeBarStartWidth / timeRemaining;

		// Track whether the game is running
		bool paused = true;

		// Draw some text
		int score = 0;
		Text messageText;
		Text scoreText;
		Font font;
		font.loadFromFile("fonts/KOMIKAP_.ttf");
		// Set the font to our message
		messageText.setFont(font);
		scoreText.setFont(font);
		// Assign the actual message
		messageText.setString("Press Enter to start!");
		scoreText.setString("Score = 0");
		// Make it really big
		messageText.setCharacterSize(75);
		scoreText.setCharacterSize(100);
		// Choose a color
		messageText.setFillColor(Color::White);
		scoreText.setFillColor(Color::White);

		// Position the text
		FloatRect textRect = messageText.getLocalBounds();

		messageText.setOrigin(textRect.left +
			textRect.width / 2.0f,
			textRect.top +
			textRect.height / 2.0f);
		messageText.setPosition(1920 / 2.0f, 1080 / 2.0f);
		
		scoreText.setPosition(20, 20);

		// Prepare 5 branches
		Texture textureBranch;
		textureBranch.loadFromFile("graphics/branch.png");

		// Set the texture for each branch sprite
		for (int i = 0; i < NUM_BRANCHES; i++) {
			branches[i].setTexture(textureBranch);
			branches[i].setPosition(-2000, -2000);
			// Set the sprite's origin to dead centre
			// We can then spin it round without changing its position
			branches[i].setOrigin(220, 20);
		}

		// Prepare the player
		Texture texturePlayer;
		texturePlayer.loadFromFile("graphics/player.png");
		Sprite spritePlayer;
		spritePlayer.setTexture(texturePlayer);
		spritePlayer.setPosition(580, 720);
		// The player starts on the left
		side playerSide = side::LEFT;
		// Prepare the gravestone
		Texture textureRIP;
		textureRIP.loadFromFile("graphics/rip.png");
		Sprite spriteRIP;
		spriteRIP.setTexture(textureRIP);
		spriteRIP.setPosition(600, 860);
		// Prepare the axe
		Texture textureAxe;
		textureAxe.loadFromFile("graphics/axe.png");
		Sprite spriteAxe;
		spriteAxe.setTexture(textureAxe);
		spriteAxe.setPosition(700, 830);

		// Line the axe up with the tree
		const float AXE_POSITION_LEFT = 700;
		const float AXE_POSITION_RIGHT = 1075;
		// Prepare the flying log
		Texture textureLog;
		textureLog.loadFromFile("graphics/log.png");
		Sprite spriteLog;
		spriteLog.setTexture(textureLog);
		spriteLog.setPosition(810, 720);
		// Some other useful log related variables
		bool logActive = false;
		float logSpeedX = 1000;
		float logSpeedY = -1500;

		// Control the player input
		bool acceptInput = false;

		// Prepare the sound
		SoundBuffer chopBuffer;
		chopBuffer.loadFromFile("sound/chop.wav");
		Sound chop;
		chop.setBuffer(chopBuffer);

		SoundBuffer deathBuffer;
		deathBuffer.loadFromFile("sound/death.wav");
		Sound death;
		death.setBuffer(deathBuffer);
		// Out of time
		SoundBuffer ootBuffer;
		ootBuffer.loadFromFile("sound/out_of_time.wav");
		Sound outOfTime;
		outOfTime.setBuffer(ootBuffer);

		while (window.isOpen())
		{

			/*
			****************************************
			Handle the players input
			****************************************
			*/

			Event event;
			while (window.pollEvent(event))
			{
				if (event.type == Event::KeyReleased && !paused)
				{
					// Listen for key presses again
					acceptInput = true;
					
					// hide the axe
					spriteAxe.setPosition(2000,
						spriteAxe.getPosition().y);
				}
			}


			if (Keyboard::isKeyPressed(Keyboard::Escape))
			{
				window.close();
			}

			// Start the game
			if (Keyboard::isKeyPressed(Keyboard::Return))
			{
				paused = false;

				// Reset the time and the score
				score = 0;
				timeRemaining = 6;

				// Make all the branches disappear
				for (int i = 1; i < NUM_BRANCHES; i++)
				{
					branchPositions[i] = side::NONE;
				}
				// Make sure the gravestone is hidden
				spriteRIP.setPosition(675, 2000);
				// Move the player into position
				spritePlayer.setPosition(580, 720);
				acceptInput = true;
			}

			// Wrap the player controls to
			// Make sure we are accepting input
			if (acceptInput)
			{
				// More code here next...
				

				// First handle pressing the right cursor key
				if (Keyboard::isKeyPressed(Keyboard::Right))
				{
					// Make sure the player is on the right
					playerSide = side::RIGHT;
					score++;

					// Add to the amount of time remaining
					timeRemaining += (2 / score) + .15;
					spriteAxe.setPosition(AXE_POSITION_RIGHT,
						spriteAxe.getPosition().y);
					spritePlayer.setPosition(1200, 720);
					// Update the branches
					updateBranches(score);
					// Set the log flying to the left
					spriteLog.setPosition(810, 720);
					logSpeedX = -5000;
					logActive = true;
					acceptInput = false;

					// Play a chop sound
					chop.play();
				}

				if (Keyboard::isKeyPressed(Keyboard::Left))
				{
					// Make sure the player is on the left
					playerSide = side::LEFT;
					score++;
					// Add to the amount of time remaining
					timeRemaining += (2 / score) + .15;
					spriteAxe.setPosition(AXE_POSITION_LEFT,
						spriteAxe.getPosition().y);
					spritePlayer.setPosition(580, 720);
					// update the branches
					updateBranches(score);
					// set the log flying
					spriteLog.setPosition(810, 720);
					
					logSpeedX = 5000;
					logActive = true;
					acceptInput = false;

					// Play a chop sound
					chop.play();
				}

			}

			/*
			****************************************
			Update the scene
			****************************************
			*/

			// Check pause status
			if (!paused) 
			{
				// Measure time
				Time dt = clock.restart();

				// Subtract from the amount of time remaining
				timeRemaining -= dt.asSeconds();
				// size up the time bar
				timeBar.setSize(Vector2f(timeBarWidthPerSecond *
					timeRemaining, timeBarHeight));

				if (timeRemaining <= 0.0f)
				{
					// Pause the game
					paused = true;

					// Change the message shown to the player
					messageText.setString("Out of time!!");
					//Reposition the text based on its new size
					FloatRect textRect = messageText.getLocalBounds();
					messageText.setOrigin(textRect.left +
						textRect.width / 2.0f,
						textRect.top +
						textRect.height / 2.0f);
					messageText.setPosition(1920 / 2.0f, 1080 / 2.0f);

					// Play the out of time sound
					outOfTime.play();
				}

				// Setup the bee
				if (!beeActive)
				{
					// How fast is the bee
					srand((int)time(0));
					beeSpeed = (rand() % 200) + 200;

					// How high is the bee
					srand((int)time(0) * 10);
					float height = (rand() % 500) + 500;
					spriteBee.setPosition(2000, height);
					beeActive = true;
				}

				// Move the bee
				else
				{
					spriteBee.setPosition(spriteBee.getPosition().x - (beeSpeed * dt.asSeconds()), spriteBee.getPosition().y);

					// Has the bee reached the left-hand edge of the screen?
					if (spriteBee.getPosition().x < -100)
					{
						// Set it up ready to be a whole new bee next frame
						beeActive = false;
					}
				}

				// Manage the clouds
				// Cloud 1
				if (!cloudsActive[0])
				{
					// How fast is the cloud
					srand((int)time(0) * 10);
					cloudsSpeed[0] = (rand() % 20);

					// How high is the cloud
					srand((int)time(0) * 10);
					float height = (rand() % 150);
					spriteClouds[0].setPosition(-200, height);
					cloudsActive[0] = true;
				}
				else
				{
					spriteClouds[0].setPosition(
						spriteClouds[0].getPosition().x +
						(cloudsSpeed[0] * dt.asSeconds()),
						spriteClouds[0].getPosition().y);

					// Has the cloud reached the right hand edge of the screen?
					if (spriteClouds[0].getPosition().x > 1920)
					{
						// Set it up ready to be a whole new cloud next frame
						cloudsActive[0] = false;
					}
				}

				// Cloud 2
				if (!cloudsActive[1])
				{
					// How fast is the cloud
					srand((int)time(0) * 20);
					cloudsSpeed[1] = (rand() % 50);

					// How high is the cloud
					srand((int)time(0) * 20);
					float height = (rand() % 300) - 150;
					spriteClouds[1].setPosition(-200, height);
					cloudsActive[1] = true;
				}
				else
				{
					spriteClouds[1].setPosition(
						spriteClouds[1].getPosition().x +
						(cloudsSpeed[1] * dt.asSeconds()),
						spriteClouds[1].getPosition().y);
					// Has the cloud reached the right hand edge of the screen?
					if (spriteClouds[1].getPosition().x > 1920)
					{
						// Set it up ready to be a whole new cloud next frame
						cloudsActive[1] = false;
					}
				}

				if (!cloudsActive[2])
				{
					// How fast is the cloud
					srand((int)time(0) * 30);
					cloudsSpeed[2] = (rand() % 100);

					// How high is the cloud
					srand((int)time(0) * 30);
					float height = (rand() % 450) - 150;
					spriteClouds[2].setPosition(-200, height);
					cloudsActive[2] = true;
				}
				else
				{
					spriteClouds[2].setPosition(
						spriteClouds[2].getPosition().x +
						(cloudsSpeed[2] * dt.asSeconds()),
						spriteClouds[2].getPosition().y);
					// Has the cloud reached the right hand edge of the screen?
					if (spriteClouds[2].getPosition().x > 1920)
					{
						// Set it up ready to be a whole new cloud next frame
						cloudsActive[2] = false;
					}
				}

				// Update the score text
				std::stringstream ss;
				ss << "Score = " << score;
				scoreText.setString(ss.str());

				// update the branch sprites
				for (int i = 0; i < NUM_BRANCHES; i++)
				{
					float height = i * 150;
					if (branchPositions[i] == side::LEFT)
					{
						// Move the sprite to the left side
						branches[i].setPosition(610, height);
						// Flip the sprite round the other way
						branches[i].setRotation(180);
					}
					else if (branchPositions[i] == side::RIGHT)
					{
						// Move the sprite to the right side
						branches[i].setPosition(1330, height);
						// Set the sprite rotation to normal
						branches[i].setRotation(0);
					}
					else
					{
						// Hide the branch
						branches[i].setPosition(3000, height);
					}
				}

				// Handle a flying log
				if (logActive)
				{
					spriteLog.setPosition(
						spriteLog.getPosition().x +
						(logSpeedX * dt.asSeconds()),
						spriteLog.getPosition().y +
						(logSpeedY * dt.asSeconds()));

					// Has the log reached the right hand edge?
					if (spriteLog.getPosition().x < -100 ||
						spriteLog.getPosition().x > 2000)
					{
						// Set it up ready to be a whole new log next frame
						logActive = false;
						spriteLog.setPosition(810, 720);
					}
				}

				// has the player been squished by a branch?
				if (branchPositions[5] == playerSide)
				{
					// death
					paused = true;
					acceptInput = false;
					// Draw the gravestone
					spriteRIP.setPosition(525, 760);
					// hide the player
					spritePlayer.setPosition(2000, 660);
					// Change the text of the message
					messageText.setString("SQUISHED!!");
					// Center it on the screen
					FloatRect textRect = messageText.getLocalBounds();
					messageText.setOrigin(textRect.left +
						textRect.width / 2.0f,
						textRect.top + textRect.height / 2.0f);
					messageText.setPosition(1920 / 2.0f,
						1080 / 2.0f);

					// Play the death sound
					death.play();
				}


			} // End if(!paused)

			

			/*
			****************************************
			Draw the scene
			****************************************
			*/

			// Clear everything from the last frame 
			window.clear();

			// Draw our game scene here
			window.draw(spriteBackground);

			// Draw the clouds
			window.draw(spriteClouds[0]);
			window.draw(spriteClouds[1]);
			window.draw(spriteClouds[2]);

			// Draw the branches
			for (int i = 0; i < NUM_BRANCHES; i++)
			{
				window.draw(branches[i]);
			}
			
			// Draw the tree
			window.draw(spriteTree);

			// Draw the player
			window.draw(spritePlayer);
			// Draw the axe
			window.draw(spriteAxe);
			// Draw the flying log
			window.draw(spriteLog);
			// Draw the gravestone
			window.draw(spriteRIP);
			
			// Draw the insect
			window.draw(spriteBee);

			// Draw the score
			window.draw(scoreText);

			// Draw the timebar
			window.draw(timeBar);

			if (paused)
			{
				// Draw our message
				window.draw(messageText);
			}

			// Show everything we just drew 
			window.display();
		}

	}
	catch(...)
	{
		//throw e;
	}
	
	return 0;
}

// Function definition
void updateBranches(int seed)
{
	// Move all the branches down one place
	for (int j = NUM_BRANCHES - 1; j > 0; j--)
	{
		branchPositions[j] = branchPositions[j - 1];
	}

	// Spawn a new branch at position 0
	// LEFT, RIGHT or NONE
	srand((int)time(0) + seed);
	int r = (rand() % 5);
	switch (r) {
	case 0:
		branchPositions[0] = side::LEFT;
		break;
	case 1:
		branchPositions[0] = side::RIGHT;
		break;
	default:
		branchPositions[0] = side::NONE;
		break;
	}
}