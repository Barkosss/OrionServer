#pragma once

#include "transferResult.hpp"
#include "transferRequest.hpp"

class TransferService {
public:
    static TransferResult execute(const TransferRequest& request);
};