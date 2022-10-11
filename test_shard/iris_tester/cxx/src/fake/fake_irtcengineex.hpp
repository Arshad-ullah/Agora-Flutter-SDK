#ifndef FAKE_IRTCENGINE_H_
#define FAKE_IRTCENGINE_H_

#include "fake_irtcengineex_internal.hpp"
#include "fake_iagoraparameter_internal.hpp"
#include <memory>

namespace agora
{
    namespace rtc
    {

        class FakeIRtcEngine : public FakeIRtcEngineExInternal
        {

        public:
            FakeIRtcEngine() : fakeIAgoraParameterInternal_(std::make_unique<agora::base::FakeIAgoraParameterInternal>())
            {
            }
            ~FakeIRtcEngine()
            {
                this->eventHandler = nullptr;
            }

            int queryInterface(INTERFACE_ID_TYPE iid, void **inter) override
            {
                if (iid == AGORA_IID_PARAMETER_ENGINE)
                {
                    inter = (void **)fakeIAgoraParameterInternal_.get();
                }
                return 0;
            }

            bool
            registerEventHandler(IRtcEngineEventHandler *eventHandler) override
            {
                this->eventHandler = eventHandler;
                return 0;
            }
            bool
            unregisterEventHandler(IRtcEngineEventHandler *eventHandler) override
            {
                this->eventHandler = nullptr;
                return 0;
            }

        public:
            IRtcEngineEventHandler *eventHandler;
            std::unique_ptr<agora::base::FakeIAgoraParameterInternal> fakeIAgoraParameterInternal_;
        };

    } // namespace rtc
} // namespace agora

#endif // FAKE_IRTCENGINE_H_