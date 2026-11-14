#include <iostream>
#include <vector>


void SiftDown(std::vector<int> &list, int i, int size){
    while (2 * i + 1 < size){
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int j = left;

            if ((right < size) && ((list[right] > list[left]))){
                j = right;
            }

            if (list[i] >= list[j]){
                break;
            }

            std::swap(list[i], list[j]);
            i = j;
    }
}



void BuildHeap(std::vector<int> &list){
    for (int i = list.size() / 2; i > 0; i--){
        SiftDown(list, i - 1, list.size());
    }
}

void delete_max(std::vector<int> &list, int size){
    std::swap(list[0], list[size - 1]);
    list.pop_back();
    SiftDown(list, 0, size - 1);

}

void HeapSort(std::vector<int> &list){
    BuildHeap(list);
    for (int size = list.size(); size > 1; size--){
        delete_max(list, size);
    }
}

void SiftUp(std::vector<int> &list, int i){
    while (i > 0){
        int parentIndex = (i - 1) / 2;
        if (list[i] > list[parentIndex]){
            std::swap(list[i], list[parentIndex]);
            i = parentIndex;
        } else{
            break;
        }
    }
}

void Insert(std::vector<int> &list, int i){
    list.push_back(i);
    SiftUp(list, list.size() -1);
}

int main(){
    int N, k;
    std::cin >> N >> k;
    std::vector<int> list(k);
    for (int i = 0; i < k; i++){
        std::cin >> list[i];
    }
    BuildHeap(list);
    for (int i = 0; i < N - k ; i++){
        int newElement;
        std::cin >> newElement;
        if (newElement <= list[0]){
            delete_max(list, k);
            Insert(list, newElement);
        }
    }
    for (int i = 0; i < k; i++){
        std::cout << list[i] << " ";
    }   
    return 0;
}