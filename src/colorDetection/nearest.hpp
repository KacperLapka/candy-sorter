#pragma once

// #include <iostream>
#include <stdint.h>
#include <cmath>


class Colors{
	uint16_t c[6];
	float normalised[6];
	//dummy values, need samples first
	//couple per color, averaged and then normalised, THAT IS IMPORTANT
	float category[5][6] = {{0.1,  0.2,  0.3,  0.1,  0.15, 0.15}, 
							{0.3,  0.2,  0.1,  0.1,  0.15, 0.15}, 
							{0.1,  0.15, 0.15, 0.1,  0.2,  0.3 }, 
							{0.15, 0.15, 0.1,  0.3,  0.2,  0.1 }, 
							{0.15, 0.3,  0.15, 0.2,  0.1,  0.1 }};
	float distances[5];


	void insertColors(uint16_t V, uint16_t B, uint16_t G, uint16_t Y, uint16_t O, uint16_t R) {
		c[0] = V;
		c[1] = B;
		c[2] = G;
		c[3] = Y;
		c[4] = O;
		c[5] = R;
		}

	void toFloat() {
		for (int i = 0; i < 6; ++i) {
			normalised[i] = static_cast<float>(c[i]);
		}
	}
	
	void normalise() {
		float sum = 0;
		for (float val : normalised) {
			sum += val;
		}
		if (sum == 0) return;
		for (float &val : normalised) {
			val /= sum;
		}
	}


	float calcDistance(int cat) {
		float sum = 0;
		for (int i = 0; i < 6; ++i) {
			float diff = (normalised[i] - category[cat][i]);
			sum += diff * diff;
		}
		return std::sqrt(sum);
	}
	
	void distancesVector() {
		for (int i = 0; i < 5; ++i) {
			distances[i] = calcDistance(i);
		}
	}

	int findMinDist() {
		float minDist = distances[0];
		int index = 0;
		for (int i = 0; i < 5 ; ++i) {
			if (minDist > distances[i]) {
				minDist = distances[i];
				index = i;
			}
		}
		return index;
	}

	public:
	
	int findGroup(uint16_t V, uint16_t B, uint16_t G, uint16_t Y, uint16_t O, uint16_t R){
		insertColors(V,B,G,Y,O,R);
		toFloat();
		normalise();
		distancesVector();
		return findMinDist();
	}

};


// using namespace std;

// int main() {

	// srand(static_cast<unsigned int>(time(nullptr)));

	// Colors detector;

	// int n = 10; // number of random tests

	// for (int t = 0; t < n; ++t) {
		// uint16_t v[6];
		// for (int i = 0; i < 6; ++i) {
			// v[i] = static_cast<uint16_t>(rand() % 501); // random 0..500
		// }

		// cout << v[0] << ", " << v[1] << ", " << v[2] << ", "
		     // << v[3] << ", " << v[4] << ", " << v[5] << "\n";
		// cout << "Test " << t << " -> group "
		     // << detector.findGroup(v[0], v[1], v[2], v[3], v[4], v[5]) << endl;
	// }


	// return 0;
// }
