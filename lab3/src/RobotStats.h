#ifndef ROBOT_STATS_H_
#define ROBOT_STATS_H_

// Текущие числовые характеристики робота целиком
struct RobotStats {
	int max_health;
	int health;
	int attack;
	int max_energy;
	int energy;
	int experience;
	int experience_for_rank;
	int rank;
	int speed;
	int vision_radius;
	int movement_points_left;
	int pending_rank_rewards;
};

#endif  // ROBOT_STATS_H_
