#include <iostream>
#include <stdint.h>
#include <cassert>

using namespace std;

class Colors{

	public:

	uint16_t c[6];
	float normalised[6];
	float category[6][6];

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

	void insertNormalise(uint16_t V, uint16_t B, uint16_t G, uint16_t Y, uint16_t O, uint16_t R) {
		insertColors(V,B,G,Y,O,R);
		toFloat();
		normalise();
	}


	void aggregate(int index) {
		for (int i = 0; i < 6; ++i) {
			category[index][i] = normalised[i]; 
		}
	}

	void average() {
		float temp[6] = {0};

		for (int row = 0; row < 6; ++row) {
			for (int col = 0; col < 6; ++col) {
				temp[col] += category[row][col];
			}
		}

		cout << "{";
		for (int col = 0; col < 6; ++col) {
			temp[col] /= 6.0f;
			cout << temp[col];
			if (col < 5) {
				cout << ",";
			}
		}
		cout << "}";
	}
};

int main() {

	Colors test;

	test.insertNormalise(100, 200, 300, 400, 500, 600);
	test.aggregate(0);

	test.insertNormalise(50, 50, 50, 50, 50, 50);
	test.aggregate(1);

	test.insertNormalise(0, 100, 0, 100, 0, 100);
	test.aggregate(2);

	test.insertNormalise(400, 0, 0, 0, 0, 0);
	test.aggregate(3);

	test.insertNormalise(10, 20, 30, 40, 50, 60);
	test.aggregate(4);

	test.insertNormalise(120, 80, 100, 60, 40, 100);
	test.aggregate(5);

	test.average();
	cout << endl;

	return 0;
}
