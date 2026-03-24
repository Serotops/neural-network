#pragma once

#include <vector>
#include <stdexcept>
#include <numeric>
#include <functional>
#include <random>
#include <cmath>
#include <iostream>
#include <sstream>
#include <cassert>
#include <iomanip>
#include <memory>

class Tensor
{
public:
    Tensor() = default;

    Tensor(std::vector<float> data, std::vector<size_t> shape)
        : data_(std::make_shared<std::vector<float>>(std::move(data))), shape_(std::move(shape)), offset_(0)
    {
        compute_strides();
        if (data_->size() != numel())
            throw std::invalid_argument("Tensor: data size != shape product");
    }

    Tensor(std::shared_ptr<std::vector<float>> data,
           std::vector<size_t> shape,
           std::vector<size_t> strides,
           size_t offset = 0)
        : data_(std::move(data)), shape_(std::move(shape)), strides_(std::move(strides)), offset_(offset)
    {
    }

private:
    std::shared_ptr<std::vector<float>> data_;
    std::vector<size_t> shape_;
    std::vector<size_t> strides_;
    size_t offset_;
};