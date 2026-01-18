#include <iostream>
#include <vector>
#include <string>

void run_vector_tests();
void run_list_tests();
void run_map_tests(); 

int main() {
    std::cout << "Running tests..." << std::endl;
    
    try {
        run_vector_tests();
        std::cout << "[+] Vector tests passed." << std::endl;
        
        run_list_tests();
        std::cout << "[+] List tests passed." << std::endl;

        run_map_tests();
        std::cout << "[+] Map tests passed." << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "[-] Tests FAILED: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}