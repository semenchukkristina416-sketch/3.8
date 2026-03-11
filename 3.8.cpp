#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct NodeStr {
    string info;
    NodeStr* link;
};

struct NodeInt {
    int info;
    NodeInt* link;
};

void enqueueStr(NodeStr*& first, NodeStr*& last, string value) {
    NodeStr* tmp = new NodeStr;
    tmp->info = value;
    tmp->link = nullptr;
    if (last != nullptr) last->link = tmp;
    last = tmp;
    if (first == nullptr) first = tmp;
}

void enqueueInt(NodeInt*& first, NodeInt*& last, int value) {
    NodeInt* tmp = new NodeInt;
    tmp->info = value;
    tmp->link = nullptr;
    if (last != nullptr) last->link = tmp;
    last = tmp;
    if (first == nullptr) first = tmp;
}


void removeByNumber(NodeStr*& first, int number) {
    if (first == nullptr || number < 1) return;

    if (number == 1) {
        NodeStr* tmp = first;
        first = first->link;
        delete tmp;
        return;
    }

    NodeStr* prev = first;
    for (int i = 1; prev->link != nullptr && i < number - 1; i++) {
        prev = prev->link;
    }

    if (prev->link != nullptr) {
        NodeStr* tmp = prev->link;
        prev->link = tmp->link;
        delete tmp;
    }
}

void printStr(NodeStr* L) {
    int i = 1;
    while (L != nullptr) {
        cout << i++ << ". " << L->info << endl;
        L = L->link;
    }
}

void printInt(NodeInt* L) {
    while (L != nullptr) {
        cout << L->info << " ";
        L = L->link;
    }
    cout << endl;
}

int main() {
    NodeStr* sFirst = nullptr, * sLast = nullptr;
    NodeInt* iFirst = nullptr, * iLast = nullptr;

    ifstream file("data.txt");
    string line;
    if (file.is_open()) {
        while (getline(file, line)) {
            enqueueStr(sFirst, sLast, line);
        }
        file.close();
    }


    int n, val;
    cout << "Skilky nomeriv dlya vydalennya vvesty? "; cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Vvedit nomer: "; cin >> val;
        enqueueInt(iFirst, iLast, val);
    }

    cout << "\nVkhidnyi spysok ryadkiv:\n";
    printStr(sFirst);

    
    NodeInt* currInt = iFirst;
    int offset = 0; 
    while (currInt != nullptr) {
        removeByNumber(sFirst, currInt->info - offset);
        offset++;
        currInt = currInt->link;
    }

    cout << "\nSpysok ryadkiv pislya vydalennya:\n";
    printStr(sFirst);

    return 0;
}