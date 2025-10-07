#include <iostream>
using namespace std;

class lib_management {
	string stu_name;
	int id;
	string book_issued;

public:
	void insert() {
		cout << "Enter name of student: ";
		cin >> stu_name;
		cout << "Enter ID: ";
		cin >> id;
		cout << "Enter book issued by student: ";
		cin >> book_issued;
	}

	void display() {
		cout << "Student Name: " << stu_name << endl;
		cout << "ID: " << id << endl;
		cout << "Book Issued: " << book_issued << endl;
	}

	bool search(int k) {
		return id == k;
	}

	void update() {
		cout << "Enter new book to be issued: ";
		cin >> book_issued;
		cout << "Book updated successfully!\n";
	}
};

int main() {
	lib_management m[20];
	int total = 0;

	while (true) {
		int choice;
		cout << "\n1. Insert\n2. Display\n3. Search\n4. Update\n5. Exit\n";
		cout << "Enter your choice: ";
		cin >> choice;

		switch (choice) {
			case 1:
				if (total < 20) {
					m[total].insert();
					total++;
				} else {
					cout << "Database full!\n";
				}
				break;

			case 2:
				for (int i = 0; i < total; i++) {
					m[i].display();
					cout << "------------------\n";
				}
				break;

			case 3: {
				int req_id;
				cout << "Enter ID to search: ";
				cin >> req_id;
				bool found = false;
				for (int i = 0; i < total; i++) {
					if (m[i].search(req_id)) {
						cout << "ID Found:\n";
						m[i].display();
						found = true;
						break;
					}
				}
				if (!found) cout << "ID Not Found\n";
				break;
			}

			case 4: {
				int stu_id;
				cout << "Enter student ID to update book: ";
				cin >> stu_id;
				bool updated = false;
				for (int i = 0; i < total; i++) {
					if (m[i].search(stu_id)) {
						m[i].update();
						updated = true;
						break;
					}
				}
				if (!updated) cout << "Student ID not found.\n";
				break;
			}

			case 5:
				cout << "Exiting Program.\n";
				return 0;

			default:
				cout << "Invalid choice. Please try again.\n";
		}
	}
}

