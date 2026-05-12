#include <iostream>
#include <string>
#include "rip.h"
#include "dijkstra.h"

using namespace std;

int main() {
    cout << "Please select the program to run:" << endl;
    cout << "1. RIP Route Update Algorithm" << endl;
    cout << "2. Dijkstra Shortest Path Algorithm" << endl;
    cout << "Please enter your choice (1 or 2): ";
    int choice;
    cin >> choice;

    if (choice == 1) {
        runRIPProgram();
    }
    else if (choice == 2) {
        runDijkstraProgram();
    }
    else {
        cout << "Invalid choice!" << endl;
        return 1;
    }

    return 0;
}