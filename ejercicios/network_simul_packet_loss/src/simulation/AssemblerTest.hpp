/// @copyright 2020 ECCI, Universidad de Costa Rica. All rights reserved
/// This code is released under the GNU Public License version 3
/// @author Jeisson Hidalgo-Céspedes <jeisson.hidalgo@ucr.ac.cr>
/// Adapted by Dannyel Obaldia Cordero <dannyel.obaldia@ucr.ac.cr>

#ifndef ASSEMBLERTEST_HPP
#define ASSEMBLERTEST_HPP

#include "Assembler.hpp"
#include "NetworkMessage.hpp"
#include "Util.hpp"
#include "Log.hpp"

#include <cstdint>

/**
 * @class AssemblerTest
 * @brief Test of an assembler class to consume, lose or requeue data packets.
*/
class AssemblerTest : public Assembler<NetworkMessage, NetworkMessage> {
  DISABLE_COPY(AssemblerTest);

  protected:
    /// Percentage of loss of data by the assembler
    double dataLoss = 0;
    /// Number of consumers created
    size_t consumerCount = 0;
    /// Counter for number of lost packets
    int lostCount = 0;

  public:
    /// Constructor
    explicit AssemblerTest(double dataLoss, size_t consumerCount);
    /// Consume or lose packets from it's execution thread
    int run() override;
    /// Manage the consuming of packets until the last one is received.
    void consumeForever() override;
    /// Process the data extracted from the queue
    void consume(NetworkMessage data) override;
};

#endif /// ASSEMBLERTEST_HPP