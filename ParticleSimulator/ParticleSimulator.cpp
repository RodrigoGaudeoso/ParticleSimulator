#include "ParticleSimulator.h"
#include "Particle.h"
#include "raylib.h"

ParticleSimulator::ParticleSimulator(int screenWidth, int screenHeight, int cellSize)
	: screenW(screenWidth),
	screenH(screenHeight),
	cellSize(cellSize),
	gridW(screenWidth / cellSize),
	gridH(screenHeight / cellSize),
	brushRadius(4),
	eraserMode(false),
	currType(Particle::Type::Sand),
	grid(gridW* gridH)
{
}


void ParticleSimulator::UpdateSand(int x, int y) {
	if (y + 1 >= gridH) return;

	int index = y * gridW + x;
	int belowIndex = (y + 1) * gridW + x;

	if (grid[belowIndex].IsEmpty()) {
		std::swap(grid[index], grid[belowIndex]);
		return;
	}

	bool tryLeft = (GetRandomValue(0, 1) == 0);

	if (tryLeft) {
		if (x > 0) {
			int downLeftIndex = (y + 1) * gridW + (x - 1);
			if (grid[downLeftIndex].IsEmpty()) {
				std::swap(grid[index], grid[downLeftIndex]);
				return;
			}
		}

		if (x < gridW - 1) {
			int downRightIndex = (y + 1) * gridW + (x + 1);
			if (grid[downRightIndex].IsEmpty()) {
				std::swap(grid[index], grid[downRightIndex]);
				return;
			}
		}
	}
	else {
		if (x < gridW - 1) {
			int downRightIndex = (y + 1) * gridW + (x + 1);
			if (grid[downRightIndex].IsEmpty()) {
				std::swap(grid[index], grid[downRightIndex]);
				return;
			}
		}
		if (x > 0) {
			int downLeftIndex = (y + 1) * gridW + (x - 1);
			if (grid[downLeftIndex].IsEmpty()) {
				std::swap(grid[index], grid[downLeftIndex]);
				return;
			}
		}
	}
}


void ParticleSimulator::UpdateWater(int x, int y) {
	if (y + 1 >= gridH) return;

	int index = y * gridW + x;
	int belowIndex = (y + 1) * gridW + x;

	if (grid[belowIndex].IsEmpty()) {
		std::swap(grid[index], grid[belowIndex]);
		return;
	}

	if (x > 0) {
		int downLeftIndex = (y + 1) * gridW + (x - 1);
		if (grid[downLeftIndex].IsEmpty()) {
			std::swap(grid[index], grid[downLeftIndex]);
			return;
		}
	}

	if (x < gridW - 1) {
		int downRightIndex = (y + 1) * gridW + (x + 1);
		if (grid[downRightIndex].IsEmpty()) {
			std::swap(grid[index], grid[downRightIndex]);
			return;
		}
	}

	bool tryLeftFirst = (GetRandomValue(0, 1) == 0);

	if (tryLeftFirst) {
		if (x > 0) {
			int leftIndex = y * gridW + (x - 1);
			if (grid[leftIndex].IsEmpty()) {
				std::swap(grid[index], grid[leftIndex]);
				return;
			}
		}
		if (x < gridW - 1) {
			int rightIndex = y * gridW + (x + 1);
			if (grid[rightIndex].IsEmpty()) {
				std::swap(grid[index], grid[rightIndex]);
				return;
			}
		}
	}
	else {
		if (x < gridW - 1) {
			int rightIndex = y * gridW + (x + 1);
			if (grid[rightIndex].IsEmpty()) {
				std::swap(grid[index], grid[rightIndex]);
				return;
			}
		}
		if (x > 0) {
			int leftIndex = y * gridW + (x - 1);
			if (grid[leftIndex].IsEmpty()) {
				std::swap(grid[index], grid[leftIndex]);
				return;
			}
		}
	}

}

void ParticleSimulator::SetCurrType() {
	switch (currType) {
	case Particle::Type::Sand:
		currType = Particle::Type::Rock;
		break;
	case Particle::Type::Rock:
		currType = Particle::Type::Water;
		break;
	case Particle::Type::Water:
		currType = Particle::Type::Sand;
		break;
	}
}

void ParticleSimulator::SetBrushRadius() {
	switch (brushRadius) {
	case 1:
		brushRadius = 2;
		break;
	case 2:
		brushRadius = 4;
		break;
	case 4:
		brushRadius = 1;
		break;
	default:
		brushRadius = 1;
		break;
	}
}

void ParticleSimulator::Update() {
	if (IsKeyPressed(KEY_SPACE)) {
		SetCurrType();
	}

	if (IsKeyPressed(KEY_B)) {
		SetBrushRadius();
	}

	if (IsKeyPressed(KEY_N)) {
		SetEraser();
	}

	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
		Vector2 mousePos = GetMousePosition();
		int gx = static_cast<int>(mousePos.x / cellSize);
		int gy = static_cast<int>(mousePos.y / cellSize);
		const bool erasing = IsEraser();

		for (int dy = -brushRadius; dy <= brushRadius; ++dy) {
			for (int dx = -brushRadius; dx <= brushRadius; ++dx) {
				int x = gx + dx;
				int y = gy + dy;

				if (x < 0 || x >= gridW || y < 0 || y >= gridH) continue;

				int idx = y * gridW + x;
					
				if (!erasing) {
					grid[idx].SetType(currType);
					grid[idx].SetColorVariant();
				}
				else {
					grid[idx].SetType(Particle::Type::Empty);
				}
			}
		}
	}

	
	for (int y = gridH - 2; y >= 0; y--) {
		for (int x = 0; x < gridW; x++) {

			int index = y * gridW + x;
			Particle::Type type = grid[index].GetType();

			switch (type)
			{
			case Particle::Type::Empty:
				break;
			case Particle::Type::Sand:
				UpdateSand(x, y);
				break;
			case Particle::Type::Water:
				UpdateWater(x, y);
				break;
			case Particle::Type::Rock:
				break;
			default:
				break;
			}
		}
	}
}

void ParticleSimulator::Draw() {
	for (int i = 0; i < static_cast<int>(grid.size()); i++) {
		const Particle& p = grid[i];
		Particle::Type type = p.GetType();
		int px = (i % gridW) * cellSize;
		int py = (i / gridW) * cellSize;

		switch (type) {
		case Particle::Type::Empty:
			break;
		case Particle::Type::Sand:
			if (p.GetColorVariant()) {
				DrawRectangle(px, py, cellSize, cellSize, BEIGE);
			}
			else {
				DrawRectangle(px, py, cellSize, cellSize, { 225, 190, 145, 255 }
				);
			}
			break;
		case Particle::Type::Water:
			DrawRectangle(px, py, cellSize, cellSize, DARKBLUE);
			break;
		case Particle::Type::Rock:
			if (p.GetColorVariant()) {
				DrawRectangle(px, py, cellSize, cellSize, GRAY);
			}
			else {
				DrawRectangle(px, py, cellSize, cellSize, { 140, 140, 160, 255 });
			}
			break;
		}
	}
}