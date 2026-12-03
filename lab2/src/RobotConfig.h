#ifndef ROBOT_CONFIG_H_
#define ROBOT_CONFIG_H_

// Начальные характеристики робота. Проверку значений делает сам Robot.
struct RobotConfig {
	int max_health;
	int attack;
	int max_energy;
	int experience_for_rank;
	int speed;
	int vision_radius;
	// 0 - у робота нет инвентаря
	int inventory_capacity;
};

#endif  // ROBOT_CONFIG_H_
