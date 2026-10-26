#ifndef PTPAUTHORITY_H
#define PTPAUTHORITY_H

#include <NetworkProcessor.h>
#include <NetworkUtils.h>
#include <ProgramComponent.h>
#include <PTPClock.h>

namespace ananas::network
{
    class PTPAuthority final : public PTPClock,
                               public NetworkProcessor
    {
    public:
        using PTPClock::PTPClock;


        void connect() override;

    protected:
        void beginImpl() override;

    public:
        void run() override;

        size_t printTo(Print &p) const override;

    private:
        void pollEventSocket();

        /**
         * Get a time in nanoseconds at which to run a task.
         *
         * @param now The current number of nanoseconds since the PTP timer was started.
         * @param interval Interval in nanoseconds between slots.
         * @param phase Offset from an exact second in nanoseconds.
         * @return The time in nanoseconds of the next slot.
         */
        constexpr NanoTime nextSlot(const NanoTime &now, NanoTime interval, int phase);

        void handle1588Interrupt() override;

        void sendAnnounceMessage();

        timespec sendSyncMessage();

        void sendFollowUpMessage(const timespec &t1);

        void sendDelayResponseMessage(const uint8_t *sourcePortID, const timespec &t4, uint16_t seqID);

        void handleDelayReqMessage(timespec &t4);

        EthernetUDP generalSocket{4};
        uint ppsCount{0};
        NanoTime nextAnnounceNs{INT64_MAX}, nextSyncNs{INT64_MAX};
        PTPV2AnnouncePacket txAnnouncePacket;
        PTPV2Packet txSyncPacket, txFollowUpPacket, rxDelayReqPacket;
        PTPV2DelayResponsePacket txDelayRespPacket;
        uint16_t syncSequenceID{0}, announceSequenceID{0};
    };
}

#endif //PTPAUTHORITY_H
