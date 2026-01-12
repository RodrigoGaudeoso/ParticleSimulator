#pragma once

#include "Particle.h"
#include <vector>

class ParticleSimulator {
public:
	ParticleSimulator(int screenWidth, int screenHeight, int cellSize);
	void Update();
	void UpdateSand(int x, int y);
	void UpdateWater(int x, int y);
	void Draw();
	void SetCurrType();
	void SetBrushRadius();
	Particle::Type GetCurrType() const { return currType; }
	int GetBrushRadius() const { return brushRadius; }
	void SetEraser() { eraserMode = !eraserMode; }
	bool IsEraser() const { return eraserMode; };
	
private:
	const int screenW;
	const int screenH;
	const int cellSize;
	const int gridW;
	const int gridH;
	int brushRadius;
	bool eraserMode;
	Particle::Type currType;
	std::vector<Particle> grid;
};