
#include <iostream>

using namespace std;

class vec {
private:

	int* arr;
	int arr_size;
	int arr_capacity;

public:

	class iterator {
	private:
		int* ptr;
	public:

		iterator(int* p) {
			ptr = p;
		}

		bool operator==(iterator other) {
			return ptr == other.ptr;
		}

		bool operator!=(iterator other) {
			return ptr != other.ptr;
		}

		int& operator*() {
			return *ptr;
		}

		iterator operator+(int other) {
			return iterator(ptr + other);
		}

		void operator+=(int other) {
			ptr += other;
		}

		iterator operator++() {
			return iterator(ptr++);
		}

		iterator operator++(int) {
			return iterator(ptr);
		}

	};

	iterator begin() {
		return iterator(arr);
	}

	iterator end() {
		return iterator(arr + arr_size);
	}


    class reverse_iterator{
        private:
            int* ptr;
        public:
            reverse_iterator(int* p){
                ptr=p;
            }
            bool operator==(reverse_iterator other){
                return ptr==other.ptr;
            }
            bool operator!=(reverse_iterator other){
                return ptr!=other.ptr;
            }
            int& operator*(){
                return *ptr;
            }
            reverse_iterator operator+(int other){
                return reverse_iterator(ptr - other);
            }
            reverse_iterator operator-(int other){
                return reverse_iterator(ptr + other);
            }
            reverse_iterator& operator++() {
                --ptr;
                return *this;
            }
            reverse_iterator operator++(int) {
                reverse_iterator old = *this;
                --ptr;
                return old;
            }
            reverse_iterator& operator--() {
                ++ptr;
                return *this;
            }
            reverse_iterator operator--(int) {
                reverse_iterator old = *this;
                ++ptr;
                return old;
            }
            int& operator[](int index) {
                return *(ptr - index); 
            }    
    };
    
    reverse_iterator rbegin(){
        return reverse_iterator(arr+arr_size);
    }
    reverse_iterator rend(){
        return reverse_iterator(arr-1);
    }





	vec() {
		arr = nullptr;
		arr_size = 0;
		arr_capacity = 0;
	}

	vec(int size) {
		if (size == 0) {
			arr = nullptr;
		}
		else {
			arr = new int[size];
		}
		arr_size = size;
		arr_capacity = size;
	}

	~vec() {
		delete[] arr;
	}

	int size() {
		return arr_size;
	}

	int capacity() {
		return arr_capacity;
	}

	void push_back(int x) {
		if (arr_size < arr_capacity) {
			arr[arr_size] = x;
			arr_size++;
		}
		else {
			if (arr_capacity == 0) {
				arr_capacity = 1;
			}
			else {
				arr_capacity *= 2;
			}
			int* new_arr = new int[arr_capacity];

			for (int i = 0; i < arr_size; i++) {
				new_arr[i] = arr[i];
			}

			new_arr[arr_size] = x;

			delete[] arr;
			arr = new_arr;
			arr_size++;

			cout << "Array resized to " << arr_capacity << endl;
		}
		cout << "Pushed back " << x << endl;
	}

	int pop_back() {
		if (arr_size == 0) {
			cout << "ERROR: cannot pop from empty vector!" << endl;
			return -1;
		}
		arr_size--;
		return arr[arr_size];
	}

	int& at(int idx) {
		return arr[idx];
	}

	int& operator[](int idx) {
		return arr[idx];
	}

};

int main() {

	vec v = vec(11);

	for (int i = 0; i < 11; i++) {
		v[i] = i;
	}

	// for (int& x : v) {
	// 	x = 123;

	// }

	// for (int x : v) {
	// 	cout << x << endl;
	// }
    vec::reverse_iterator rstart = v.rbegin();
    vec::reverse_iterator rend = v.rend();
    while (rstart!=rend){
        cout << *rstart <<" ";
        rstart++;
    }
    cout << "\n\n";
    rstart = v.rbegin();
    while (rstart!=rend){
        cout << *rend <<" ";
        rend--;
    }
    cout << "\n\n";
    rstart = v.rbegin();

    vec::reverse_iterator rcopy = v.rbegin();
    if (rstart == rcopy){
        cout <<"1"<<endl;
    }else{
        cout<<"0"<<endl;
    }
    vec::reverse_iterator advanced = rstart + 7; 
    cout << *advanced << endl;
    
    vec::reverse_iterator retreated = advanced - 3; 
    cout << *retreated << endl;



	//vec::iterator start = v.begin();
	//vec::iterator end = v.end();
	

	/*
	while (start != end) {
		cout << *start << endl;

		start++;
	}
	*/


}
