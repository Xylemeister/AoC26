


#include <string>
#include <iostream>
#include <unordered_map>
#include <vector>

std::unordered_map<char, int> mapping = 
{
	{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}
};

int main () {
	std::string input;
	std::cin >> input;
	std::vector cnt(6, 0);

	int cum = 0;

	for (char a : input){
		cnt[mapping[a]]++;
	}

	cum += cnt[0] * 6;
	int skip = 0;
	for (int i = 5; i > 0; i--){
		if (cnt[i] == 0) {
			skip++;
			continue;
		}

		cum += 5 - skip; 
		skip = 0; 

		cnt[i] -= 1; 
		cum += cnt[i] * 6;
	}


	std::cout << cum << "\n";
}
