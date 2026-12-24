template <typename It>
void Span::addRange(It first, It second){
    size_t size_gap = std::distance(first, second);
    if (_numbers.size() + size_gap > _max){
        throw std::runtime_error("Rang is more than the space.");
    }
    while (first != second){
        addNumber(*first);
        ++first;
    }
}
