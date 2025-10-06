/// @copyright 2020 ECCI, Universidad de Costa Rica. All rights reserved
/// This code is released under the GNU Public License version 3
/// @author Jeisson Hidalgo-Céspedes <jeisson.hidalgo@ucr.ac.cr>
#ifndef PACKAGER_HPP
#define PACKAGER_HPP

#include <unordered_map>
#include <vector>
#include "Dispatcher.hpp"
#include "HttpRequest.hpp"

template <typename KeyType, typename DataType>
class Packager : public Dispatcher<KeyType, DataType> {
  DISABLE_COPY(Packager);

 public:
  /// Constructor
  explicit Packager(Queue<DataType> *consumingQueue = nullptr,
                    const DataType &stopCondition = DataType(),
                    bool createOwnQueue = false)
      : Dispatcher<KeyType, DataType>(consumingQueue, stopCondition,
                                      createOwnQueue) {}

  /// Destructor
  virtual ~Packager() {}

  /**
   * @brief Override to process data
   *
   * This method processes incoming data, stores it in a map based on its key,
   * and checks if the request associated with the data is complete. If the
   * request is complete, it enqueues all related data and clears the stored
   * data for that key.
   *
   * @param data The incoming data to be processed.
   */
  void consume(DataType data) override {
    KeyType key = this->extractKey(data);
    this->sums[key].push_back(data);
    if (isRequestComplete(
            data.isComplete())) {  // ssuming DataType is a httpRequest
      for (const auto &data : this->sums[key]) {
        this->toQueues[key]->enqueue(
            data);  // Enqueue all data for the completed request
      }
      this->sums.erase(key);  // Clear the sums for the completed request
    }
  }

  /**
   * @brief Extract the key from the data
   *
   * This method extracts the key from the given data.
   *
   * @param data The data from which to extract the key.
   * @return KeyType The extracted key.
   */
  KeyType extractKey(const DataType &data) const override {
    // Assuming DataType has a method getKey() that returns KeyType
    return data.getKey();
  }

 private:
  /// Map to store the sums for each request
  std::unordered_map<KeyType, std::vector<DataType>> sums;
};

#endif  // PACKAGER_HPP
