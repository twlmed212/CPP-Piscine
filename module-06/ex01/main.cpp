#include "Serializer.hpp"
#include <iostream>

int main()
{
    // stack object
    Data data;
    data.id = 42;
    data.name = "Mohamed";

    uintptr_t raw = Serializer::serialize(&data);
    Data* back = Serializer::deserialize(raw);

    std::cout << "=== Stack object ===" << std::endl;
    std::cout << "original:     " << &data << std::endl;
    std::cout << "raw:          " << raw << std::endl;
    std::cout << "deserialized: " << back << std::endl;
    std::cout << (back == &data ? "OK: same pointer" : "KO: different pointer") << std::endl;
    std::cout << "id = " << back->id << ", name = " << back->name << std::endl;

    // change the deserialized pointer, will lead to change the original as ell
    back->id = 21;
    std::cout << "after back->id = 21, data.id = " << data.id << std::endl;

    // heap object
    Data* heap = new Data;
    heap->id = 7;
    heap->name = "Said";

    Data* heapBack = Serializer::deserialize(Serializer::serialize(heap));

    std::cout << std::endl << "=== Heap object ===" << std::endl;
    std::cout << (heapBack == heap ? "OK: same pointer" : "KO: different pointer") << std::endl;
    std::cout << "id = " << heapBack->id << ", name = " << heapBack->name << std::endl;
    delete heap;

    // NULL pointer
    Data* null = Serializer::deserialize(Serializer::serialize(NULL));

    std::cout << std::endl << "=== NULL pointer ===" << std::endl;
    std::cout << (null == NULL ? "OK: still NULL" : "KO: not NULL") << std::endl;

    return 0;
}