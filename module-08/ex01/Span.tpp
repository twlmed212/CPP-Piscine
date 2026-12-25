template <typename It>
void Span::addRange(It first, It second){
    size_t size_gap = std::distance(first, second);
    if (_numbers.size() + size_gap > _max){
        throw NoSpaceException();
    }
    while (first != second){
        addNumber(*first);
        ++first;
    }
}
