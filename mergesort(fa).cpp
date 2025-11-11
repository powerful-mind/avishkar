#include <bits/stdc++.h>
using namespace std;

struct Transaction {
    int id;
    double amount;
    string sender;
    string receiver;

    // Constructor using 'this'
    Transaction(int id, double amount, string sender, string receiver) {
        this->id = id;
        this->amount = amount;
        this->sender = sender;
        this->receiver = receiver;
    }
};

// Merge function
void merge(vector<Transaction> &arr, int low, int mid, int high) {
    vector<Transaction> temp;
    int left = low, right = mid + 1;

    while (left <= mid && right <= high) {
        if (arr[left].amount <= arr[right].amount) {
            temp.push_back(arr[left++]);
        } else {
            temp.push_back(arr[right++]);
        }
    }
    while (left <= mid) temp.push_back(arr[left++]);
    while (right <= high) temp.push_back(arr[right++]);

    for (int i = low; i <= high; i++)
        arr[i] = temp[i - low];
}

// Merge sort
void mergesort(vector<Transaction> &arr, int low, int high) {
    if (low >= high) return;
    int mid = (low + high) / 2;
    mergesort(arr, low, mid);
    mergesort(arr, mid + 1, high);
    merge(arr, low, mid, high);
}

int main() {
    int n;
    cout << "Enter number of transactions: ";
    cin >> n;

    vector<Transaction> arr;
    for (int i = 0; i < n; i++) {
        int id;
        double amount;
        string sender, receiver;

        cout << "Enter transaction " << i + 1 << " ID: ";
        cin >> id;
        cout << "Enter amount: ";
        cin >> amount;
        cout << "Enter sender name: ";
        cin >> ws; // to consume any leftover newline
        getline(cin, sender);
        cout << "Enter receiver name: ";
        getline(cin, receiver);

        // Create transaction and add to vector
        arr.push_back(Transaction(id, amount, sender, receiver));
    }

    cout << "\nTransactions before sorting by amount:\n";
    for (auto &t : arr) {
        cout << "ID:" << t.id << " Amount:" << t.amount
             << " Sender:" << t.sender << " Receiver:" << t.receiver << endl;
    }

    mergesort(arr, 0, n - 1);

    cout << "\nTransactions after sorting by amount:\n";
    for (auto &t : arr) {
        cout << "ID:" << t.id << " Amount:" << t.amount
             << " Sender:" << t.sender << " Receiver:" << t.receiver << endl;
    }

    return 0;
}
