#pragma once

#include "transferResult.h"
#include "transferRequest.h"

class TransferService {
public:
    static TransferResult execute(const TransferRequest& request);
};