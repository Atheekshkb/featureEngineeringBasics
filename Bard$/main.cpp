#include "bard.h"
#include <iostream>
#include <fstream>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <input_file> <output_file>" << std::endl;
        return 1;
    }
    
    std::string inputFile = argv[1];
    std::string outputFile = argv[2];
    
    // Create Bard object and read Shakespeare text
    Bard bard;
    bard.readFile("shakespeare-cleaned.txt");
    
    // Open input file
    std::ifstream inFile(inputFile);
    if (!inFile.is_open()) {
        std::cerr << "Error opening input file: " << inputFile << std::endl;
        return 1;
    }
    
    // Open output file
    std::ofstream outFile(outputFile);
    if (!outFile.is_open()) {
        std::cerr << "Error opening output file: " << outputFile << std::endl;
        return 1;
    }
    
    // Process queries
    int length, rank;
    while (inFile >> length >> rank) {
        std::string result = bard.bardQuery(length, rank);
        outFile << result << std::endl;
    }
    
    inFile.close();
    outFile.close();
    
    return 0;
}
