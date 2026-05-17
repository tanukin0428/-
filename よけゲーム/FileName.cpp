#include <raylib.h>
#include <ctime>
#include <cmath>
#include <cstdlib>

struct Enemy
{
	Vector2 pos;
	Vector2 vel;
	float radius;
	Color color;
};

int main()
{
	bool gameover = false;
	bool started = false;

	float GameTime = 0.0f;
	int score = 0;
	int bestscore = 0;
	float changeTimer = 10.0f;

	srand((unsigned)time(nullptr));

	const int enemycount = 10;
	Enemy enemies[enemycount];
	for (int i = 0; i < enemycount; i++)
	{
		enemies[i].pos = { 380,300 };
		enemies[i].vel = { (float)(rand() % (i + 1)) + 1 , (float)(rand() % (i + 1)) + 1 };
		enemies[i].radius = 10;
		enemies[i].color = RED;
	}
	Enemy enemies2[enemycount];
	for (int k = 0; k < enemycount; k++)
	{
		enemies2[k].pos = { 400,200 };
		enemies2[k].vel = { (float)(rand() % (k + 1)) + 1 , (float)(rand() % (k + 1)) + 1 };
		enemies2[k].radius = 10;
		enemies2[k].color = RED;
	}

	InitWindow(800, 450, "ÇÊÇØÉQÅ[ÉÄ");
	HideCursor();
	DisableCursor();
	SetTargetFPS(60);

	Vector2 cursorPos = { 400, 225 };

	while (!WindowShouldClose())
	{
		//é©ï™
		Vector2 delta = GetMouseDelta();

		//ï`é 
		BeginDrawing();
		ClearBackground(WHITE);
		//ï«
		DrawRectangle(0, 0, 800, 5, BLACK);
		DrawRectangle(0, 0, 5, 450, BLACK);
		DrawRectangle(0, 445, 800, 5, BLACK);
		DrawRectangle(795, 0, 5, 450, BLACK);
		DrawCircle(cursorPos.x, cursorPos.y, 10, gameover ? GRAY : BLUE);//é©ï™

		DrawText(TextFormat("SCORE: %d", score), 30, 30, 12, MAROON);
		DrawText(TextFormat("TIME: %.f", GameTime), 30, 50, 12, MAROON);
		DrawText(TextFormat("BESTSCORE: %d", bestscore), 30, 10, 12, MAROON);


		cursorPos.x += delta.x * 0.5;
		cursorPos.y += delta.y * 0.5;

		if (cursorPos.x < 10) cursorPos.x = 10;
		if (cursorPos.x > 790) cursorPos.x = 790;
		if (cursorPos.y < 10) cursorPos.y = 10;
		if (cursorPos.y > 440) cursorPos.y = 440;

		if (!started)
		{
			DrawText("PRESS R TO START", 220, 200, 30, MAROON);

			if (IsKeyPressed(KEY_R))
			{
				started = true;
			}
		}

		else if (!gameover)
		{
			GameTime += GetFrameTime();
			score = GameTime * 150;

			for (int i = 0; i < enemycount; i++)
			{
				if (CheckCollisionCircles(cursorPos, 10, enemies[i].pos, enemies[i].radius))
				{
					gameover = true;
				}

				if (!gameover)
				{
					//ìG
					enemies[i].pos.x += enemies[i].vel.x;
					enemies[i].pos.y += enemies[i].vel.y;

					float minX = 5.0f + enemies[i].radius;
					float maxX = 795.0f - enemies[i].radius;
					float minY = 5.0f + enemies[i].radius;
					float maxY = 445.0f - enemies[i].radius;

					// ç∂âEÇÃï«
					if (enemies[i].pos.x <= minX)
					{
						enemies[i].pos.x = minX;           // ÇﬂÇËçûÇ›ñhé~
						enemies[i].vel.x = -enemies[i].vel.x;   // îΩéÀ
					}
					else if (enemies[i].pos.x >= maxX)
					{
						enemies[i].pos.x = maxX;
						enemies[i].vel.x = -enemies[i].vel.x;
					}

					// è„â∫ÇÃï«
					if (enemies[i].pos.y <= minY)
					{
						enemies[i].pos.y = minY;
						enemies[i].vel.y = -enemies[i].vel.y;
					}
					else if (enemies[i].pos.y >= maxY)
					{
						enemies[i].pos.y = maxY;
						enemies[i].vel.y = -enemies[i].vel.y;
					}
				}
			}
			//éûä‘àÀë∂ÇÃë¨ìxïœâª
			changeTimer -= GetFrameTime();
			if (changeTimer <= 0.0f)
			{
				for (int i = 0; i < enemycount; i++)
				{
					enemies[i].vel = { (float)(rand() % (i + 1)) + 1 , (float)(rand() % (i + 1)) + 1 };
					changeTimer += 10.0f;
				}
			}
		}

		for (int i = 0; i < enemycount; i++)
		{
			DrawCircleV(enemies[i].pos, enemies[i].radius, enemies[i].color);//ìG
		}

		if (!gameover && started && GameTime >= 28.0f && GameTime < 30.0f)
		{
			bool blink = fmodf(GameTime, 0.5f) < 0.25f; // 0.25ïbÇ≤Ç∆Ç…ì_ñ≈
			if (blink) DrawText("WARNING! +10 ENEMIES", 180, 120, 30, RED);
		}

		if (started && !gameover && GameTime >= 30)
		{
			for (int k = 0; k < enemycount; k++)
			{
				if (CheckCollisionCircles(cursorPos, 10, enemies2[k].pos, enemies2[k].radius))
				{
					gameover = true;
				}

				if (!gameover)
				{
					//ìG
					enemies2[k].pos.x += enemies2[k].vel.x;
					enemies2[k].pos.y += enemies2[k].vel.y;

					float minX = 5.0f + enemies2[k].radius;
					float maxX = 795.0f - enemies2[k].radius;
					float minY = 5.0f + enemies2[k].radius;
					float maxY = 445.0f - enemies2[k].radius;

					// ç∂âEÇÃï«
					if (enemies2[k].pos.x <= minX)
					{
						enemies2[k].pos.x = minX;           // ÇﬂÇËçûÇ›ñhé~
						enemies2[k].vel.x = -enemies2[k].vel.x;   // îΩéÀ
					}
					else if (enemies2[k].pos.x >= maxX)
					{
						enemies2[k].pos.x = maxX;
						enemies2[k].vel.x = -enemies2[k].vel.x;
					}

					// è„â∫ÇÃï«
					if (enemies2[k].pos.y <= minY)
					{
						enemies2[k].pos.y = minY;
						enemies2[k].vel.y = -enemies2[k].vel.y;
					}
					else if (enemies2[k].pos.y >= maxY)
					{
						enemies2[k].pos.y = maxY;
						enemies2[k].vel.y = -enemies2[k].vel.y;
					}
				}
			}

			for (int k = 0; k < enemycount; k++)
			{
				DrawCircleV(enemies2[k].pos, enemies2[k].radius, enemies2[k].color);//ìG2
			}
		}

		if (gameover)
		{
			DrawText("GAME OVER", 300, 170, 30, MAROON);
			DrawText(TextFormat("SCORE: %d", score), 300, 200, 30, MAROON);
			DrawText("PRESS R TO START", 220, 230, 30, MAROON);
		}

		if (gameover && IsKeyPressed(KEY_R))
		{
			//èâä˙âª
			gameover = false;
			started = false;

			GameTime = 0.0f;
			score = 0;
			changeTimer = 10.0f;

			for (int i = 0; i < enemycount; i++)
			{
				enemies[i].pos = { 380,300 };
				enemies[i].vel = { (float)(rand() % (i + 1)) + 1 , (float)(rand() % (i + 1)) + 1 };
				enemies[i].radius = 10;
				enemies[i].color = RED;
			}

			for (int k = 0; k < enemycount; k++)
			{
				enemies2[k].pos = { 400,200 };
				enemies2[k].vel = { (float)(rand() % (k + 1)) + 1 , (float)(rand() % (k + 1)) + 1 };
				enemies2[k].radius = 10;
				enemies2[k].color = RED;
			}

		}

		if (gameover && score > bestscore) bestscore = score;

		EndDrawing();

	}


	EnableCursor();
	ShowCursor();

	CloseWindow();
	return 0;
}
