#include <ostream>
#include <stdexcept>
#include "List.h"

template <typename T> 
class ListArray : public List<T> {

    private:
        T* arr;
	int max;
	int n;
	static const int MINSIZE;
	void resize (int new_size);

    public:
        ListArray();
	~ListArray() override;
	T operator[](int pos);
	friend std::ostream &operator << (std::ostream &out, ListArray<T> &list);	
    
};
