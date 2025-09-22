#include <vector>
#include <fstream>
#include <cmath>
#include <iostream>
#include <cstdint>

//#include <quadmath.h>

/*
Approximate the (unique) Lebesgue-absolutely-continuous measure invariant under the map
 (x,y)->( 1/y - floor(1/y), x/y - floor(x/y) ) on (0,1)^2.
we can thus approximate this measure by 
sum_{n<= N} dirac_delta(f^n(p_0)).
And we can then 
*/
int main() {
	double x = 0.318309886184;
	double y = 0.101321183642;
	//__float128 x = 0.318309886184; // arbitrary numbers
	//__float128 y = 0.101321183642; // actually x=1/pi and y=1/pi^2

	
	const constexpr unsigned int N = 400; // dimension of the first output array
	const constexpr unsigned int N2 = 50; // dimension of the second output array
	//const constexpr uint64_t n_iter (100'000'000'000); // number of iterations
	const constexpr uint64_t n_iter (10'000'000'000); // number of iterations
	
	std::vector<std::vector<unsigned int>> histogram(N, std::vector<unsigned int>(N, 0));
	std::vector<std::vector<unsigned int>> histogram2(N, std::vector<unsigned int>(N, 0));
	//std::vector<int> vector1(N, 0);
	
	for(uint64_t n = 0; n != n_iter; ++n) {
		if(n %  (n_iter/100) == 0) std::cout << 1+(n * 100) / n_iter << "%... " << std::flush;
		if(std::floor(1.0/y) < N2 && std::floor(x/y) < N2) {
		    histogram2[std::floor(1.0/y)][std::floor(x/y)] += 1;
		} 
		auto swap = x;
		x = 1.0/y  - std::floor(1.0/y);
		y = swap/y - std::floor(swap/y);
				
		unsigned int i = std::floor(x * ((double) N));
		unsigned int j = std::floor(y * ((double) N));
		histogram[i][j] += 1;
	}
	std::cout << "\n";
	
	std::ofstream file;
	file.open ("out.txt");
	for(int i = 0; i != N; ++i){
		for(int j = 0; j != N; ++j){
			file << histogram[i][j] << ", ";
		}
	}
	file.close();
	file.open ("out2.txt");
	for(int i = 0; i != N2; ++i){
		for(int j = 0; j != N2; ++j){
			file << histogram2[i][j] << ", ";
		}
	}
	file.close();
	/*std::cout << "rho(1,0)=" << histogram[N-1][0] << "\n";
	std::cout << "rho(0.99,0)=" << histogram[N-2][0] << "\n";
	std::cout << "rho(0.98,0)=" << histogram[N-3][0] << "\n";
	std::cout << "rho(0.97,0)=" << histogram[N-4][0] << "\n";
	std::cout << "rho(1,0.01)=" << histogram[N-1][1] << "\n";
	std::cout << "rho(0.99,0.01)=" << histogram[N-2][1] << "\n";
	std::cout << "rho(0.98,0.01)=" << histogram[N-3][1] << "\n";
	std::cout << "rho(1,0.02)=" << histogram[N-1][2] << "\n";
	std::cout << "rho(0.99,0.02)=" << histogram[N-2][2] << "\n";
	std::cout << "rho(1,0.97)=" << histogram[N-1][3] << "\n";*/
}
