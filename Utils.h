#pragma once
#include <string>
#include "Transaction.h"

namespace Utils {
    std::string formatAmount(long long amount);
    long long parseAmount(const std::string& amount);
    std::string toString(TransactionType type);
    TransactionType parseTransactionType(const std::string& transactionType);
}
