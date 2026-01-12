#include "raylib.h"
#include "ParticleSimulator.h"
#include "Particle.h"

static void DrawMenuScreen(int screenW, int screenH)
{
	const char* title = "Particle Simulator";
	const char* line1 = "ENTER  - Start";
	const char* line2 = "ESC    - Quit";
	const char* line3 = "LMB    - Paint particles";
	const char* line4 = "SPACE  - Change particle type";
	const char* line5 = "B      - Change brush radius";
	const char* line6 = "N      - Switch to eraser mode";

	int titleSize = 40;
	int textSize = 20;

	int titleW = MeasureText(title, titleSize);
	DrawText(title, (screenW - titleW) / 2, screenH / 2 - 180, titleSize, RAYWHITE);

	int y = screenH / 2 - 90;
	DrawText(line1, screenW / 2 - 140, y, textSize, RAYWHITE); y += 28;
	DrawText(line2, screenW / 2 - 140, y, textSize, RAYWHITE); y += 28;
	DrawText(line3, screenW / 2 - 140, y, textSize, RAYWHITE); y += 28;
	DrawText(line4, screenW / 2 - 140, y, textSize, RAYWHITE); y += 28;
	DrawText(line5, screenW / 2 - 140, y, textSize, RAYWHITE); y += 28;
	DrawText(line6, screenW / 2 - 140, y, textSize, RAYWHITE);
}


static const char* ParticleTypeToString(Particle::Type t)
{
	switch (t) {
	case Particle::Type::Sand:  return "Sand";
	case Particle::Type::Water: return "Water";
	case Particle::Type::Rock: return "Rock";
	case Particle::Type::Empty: return "Empty";
	default:          return "Unknown";
	}
}

	static void DrawKeybindsTopRight(int screenW, int brushRadius, const char* particleName, bool eraserMode)
	{
		const int fontSize = 18;
		const int pad = 10;
		const int lineH = fontSize + 6;

		const char* k1 = "SPACE - change particle type";
		const char* k2 = "B     - change brush radius";
		const char* k3 = "N     - switch to eraser mode";

		char s1[64];
		char s2[64];
		char s3[64];
		snprintf(s1, sizeof(s1), "Brush: %d", brushRadius);
		snprintf(s2, sizeof(s2), "Particle: %s", particleName ? particleName : "Unknown");
		snprintf(s3, sizeof(s3), "Mode: %s", eraserMode ? "Eraser" : "Paint");

		int w1 = MeasureText(k1, fontSize);
		int w2 = MeasureText(k2, fontSize);
		int w3 = MeasureText(k3, fontSize);

		int ws1 = MeasureText(s1, fontSize);
		int ws2 = MeasureText(s2, fontSize);
		int ws3 = MeasureText(s3, fontSize);

		int maxW = w1;
		if (w2 > maxW) maxW = w2;
		if (w3 > maxW) maxW = w3;
		if (ws1 > maxW) maxW = ws1;
		if (ws2 > maxW) maxW = ws2;
		if (ws3 > maxW) maxW = ws3;

		int boxW = maxW + pad * 2;
		int boxH = pad * 2 + lineH * 6; 

		int x = screenW - boxW - 12;
		int y = 12;

		DrawRectangle(x, y, boxW, boxH, Fade(BLACK, 0.6f));
		DrawRectangleLines(x, y, boxW, boxH, Fade(RAYWHITE, 0.35f));

		DrawText(k1, x + pad, y + pad + lineH * 0, fontSize, RAYWHITE);
		DrawText(k2, x + pad, y + pad + lineH * 1, fontSize, RAYWHITE);
		DrawText(k3, x + pad, y + pad + lineH * 2, fontSize, RAYWHITE);

		DrawText(s1, x + pad, y + pad + lineH * 3, fontSize, RAYWHITE);
		DrawText(s2, x + pad, y + pad + lineH * 4, fontSize, RAYWHITE);
		DrawText(s3, x + pad, y + pad + lineH * 5, fontSize, RAYWHITE);
	}


int main() {
	const int screenWidth = 800;
	const int screenHeight = 800;

	InitWindow(screenWidth, screenHeight, "Particle Simulator");
	SetTargetFPS(60);

	ParticleSimulator simulator(screenWidth, screenHeight, 4);

	enum class AppState { Menu, Running };
	AppState state = AppState::Menu;

	while (!WindowShouldClose()) {

		if (state == AppState::Menu) {
			if (IsKeyPressed(KEY_ENTER)) {
				state = AppState::Running;
			}
		}
		else {
			simulator.Update();

			if (IsKeyPressed(KEY_M)) {
				state = AppState::Menu;
			}
		}

		BeginDrawing();
		ClearBackground(BLACK);

		if (state == AppState::Menu) {
			DrawMenuScreen(screenWidth, screenHeight);
		}
		else {
			simulator.Draw();
			DrawKeybindsTopRight(screenWidth, simulator.GetBrushRadius(), ParticleTypeToString(simulator.GetCurrType()), simulator.IsEraser());

		}

		EndDrawing();
	}

	CloseWindow();
	return 0;
}