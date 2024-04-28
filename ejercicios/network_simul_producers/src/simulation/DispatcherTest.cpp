/// @copyright 2020 ECCI, Universidad de Costa Rica. All rights reserved
/// This code is released under the GNU Public License version 3
/// @author Jeisson Hidalgo-Céspedes <jeisson.hidalgo@ucr.ac.cr>

#include "DispatcherTest.hpp"
#include "Util.hpp"

DispatcherTest::DispatcherTest(int dispatcherDelay, int producerCount)
  : dispatcherDelay(dispatcherDelay)
  , producerCount(producerCount) {
}

void DispatcherTest::consumeForever() {
  assert(this->consumingQueue);
  int zeros = 0;
  while (true) {
    // Get the next data to consume, or block while queue is empty
    const NetworkMessage& data = this->consumingQueue->pop();
    // If data is the stop condition, stop the loop
    if ( data == this->stopCondition ) {
      if(++zeros == this->producerCount){
        break;
      } else {
        continue;
      }
    }
    // Process this data
    this->consume(data);
  }
}
int DispatcherTest::run() {
  // Dispatch all the network messages we receive to their respective queues
  this->consumeForever();

  // If we exited from the forever loop, the finish message was received
  // For this simulation is OK to propagate it to all the queues
  for ( const auto& pair : this->toQueues ) {
    pair.second->push(NetworkMessage());
  }

  return EXIT_SUCCESS;
}

int DispatcherTest::extractKey(const NetworkMessage& data) const {
  // Propagate a message requires time, simulate it
  // IMPORTANT: This simulation uses sleep() to mimic the process of propagating
  // a message. However, you must NEVER use sleep() for real projects
  Util::sleepFor(this->dispatcherDelay);

  // Return the target where this message is going to
  // as the key to find the queue
  return data.target;
}
