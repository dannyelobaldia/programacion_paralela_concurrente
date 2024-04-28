/// @copyright 2020 ECCI, Universidad de Costa Rica. All rights reserved
/// This code is released under the GNU Public License version 3
/// @author Jeisson Hidalgo-Céspedes <jeisson.hidalgo@ucr.ac.cr>
/// Adapted by Dannyel Obaldia Cordero <dannyel.obaldia@ucr.ac.cr>

#include "AssemblerTest.hpp"

AssemblerTest::AssemblerTest(double dataLoss, size_t consumerCount)
	: dataLoss(dataLoss)
	, consumerCount(consumerCount) {
	}

int AssemblerTest::run() {
	this->consumeForever();
  // Log the messages lost by the assembler
	Log::append(Log::INFO, "Assembler", std::to_string(this->lostCount)
    + " messages lost");
	
	return EXIT_SUCCESS;
}

void AssemblerTest::consumeForever() {
	assert(this->consumingQueue);
	while(true) {
		const NetworkMessage& data = this->consumingQueue->pop();
		if(data == this->stopCondition) {
      // By design, when encountering stop condition, send the empty packet back
      // at the producing queue before ending operation.
			this->producingQueue->push(data);
			break;
		}

    // Calculate the probability of loss with integer and decimals separately
		double intPart = static_cast<double>(Util::random(0, 100));
		double decPart = static_cast<double>(Util::random(0, 100));
		double probability = intPart + (decPart / 100.0);
		
    // if below the data loss percentage, lose (consume) the data packet
		if(probability < this->dataLoss){
			consume(data);
		} else {
      // get a new target for the packet between the real consumers
			int newTarget = 1 + Util::random(0, this->consumerCount);
			newTarget = (uint16_t)newTarget;
      // create a new similar packet with the new info
			NetworkMessage newData = NetworkMessage(newTarget, data.source
				, data.messageNumber);
      // send back the copy of the received packet
			this->producingQueue->push(newData);
		}
	}
} 

void AssemblerTest::consume(NetworkMessage data) {
  // lose the data and add to the lost counter of the class
	(void)data;
	this->lostCount++;
}