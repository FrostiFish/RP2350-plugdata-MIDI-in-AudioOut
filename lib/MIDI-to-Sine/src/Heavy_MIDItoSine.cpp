/**
 * Copyright (c) 2025 Enzien Audio, Ltd.
 * 
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 * 
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions, and the following disclaimer.
 * 
 * 2. Redistributions in binary form must reproduce the phrase "powered by heavy",
 *    the heavy logo, and a hyperlink to https://enzienaudio.com, all in a visible
 *    form.
 * 
 *   2.1 If the Application is distributed in a store system (for example,
 *       the Apple "App Store" or "Google Play"), the phrase "powered by heavy"
 *       shall be included in the app description or the copyright text as well as
 *       the in the app itself. The heavy logo will shall be visible in the app
 *       itself as well.
 * 
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 * 
 */

#include "Heavy_MIDItoSine.hpp"

#include <new>

#define Context(_c) static_cast<Heavy_MIDItoSine *>(_c)


/*
 * C Functions
 */

extern "C" {
  HV_EXPORT HeavyContextInterface *hv_MIDItoSine_new(double sampleRate) {
    // allocate aligned memory
    void *ptr = hv_malloc(sizeof(Heavy_MIDItoSine));
    // ensure non-null
    if (!ptr) return nullptr;
    // call constructor
    new(ptr) Heavy_MIDItoSine(sampleRate);
    return Context(ptr);
  }

  HV_EXPORT HeavyContextInterface *hv_MIDItoSine_new_with_options(double sampleRate,
      int poolKb, int inQueueKb, int outQueueKb) {
    // allocate aligned memory
    void *ptr = hv_malloc(sizeof(Heavy_MIDItoSine));
    // ensure non-null
    if (!ptr) return nullptr;
    // call constructor
    new(ptr) Heavy_MIDItoSine(sampleRate, poolKb, inQueueKb, outQueueKb);
    return Context(ptr);
  }

  HV_EXPORT void hv_MIDItoSine_free(HeavyContextInterface *instance) {
    // call destructor
    Context(instance)->~Heavy_MIDItoSine();
    // free memory
    hv_free(instance);
  }
} // extern "C"







/*
 * Class Functions
 */

Heavy_MIDItoSine::Heavy_MIDItoSine(double sampleRate, int poolKb, int inQueueKb, int outQueueKb)
    : HeavyContext(sampleRate, poolKb, inQueueKb, outQueueKb) {
  numBytes += sPhasor_init(&sPhasor_8uOqGC8t, sampleRate);
  numBytes += sLine_init(&sLine_IBB7VVsp);
  numBytes += cBinop_init(&cBinop_PS1k9Bxh, 1.0f); // __pow
  numBytes += cSlice_init(&cSlice_3LYYOwbQ, 2, 1);
  numBytes += cSlice_init(&cSlice_Iap0L0qz, 1, 1);
  numBytes += cSlice_init(&cSlice_ecdMuK9X, 0, 1);
  numBytes += cVar_init_f(&cVar_DRx2jdQF, 0.0f);
  numBytes += cIf_init(&cIf_uhkb304t, false);
  numBytes += cIf_init(&cIf_2XnzFMv0, false);
  numBytes += cIf_init(&cIf_8rljSKZv, false);
  numBytes += cIf_init(&cIf_mQxxEkiC, false);
  numBytes += cIf_init(&cIf_cS78DeLY, false);
  numBytes += cBinop_init(&cBinop_Al2nJn8x, 0.0f); // __eq
  numBytes += sVarf_init(&sVarf_szvTjSWF, 0.0f, 0.0f, false);
  numBytes += cPack_init(&cPack_fTKTKIlx, 3, 0.0f, 0.0f, 0.0f);
  numBytes += cVar_init_f(&cVar_UXSVXBu0, 0.0f);
  
  // schedule a message to trigger all loadbangs via the __hv_init receiver
  scheduleMessageForReceiver(0xCE5CC65B, msg_initWithBang(HV_MESSAGE_ON_STACK(1), 0));
}

Heavy_MIDItoSine::~Heavy_MIDItoSine() {
  cPack_free(&cPack_fTKTKIlx);
}

HvTable *Heavy_MIDItoSine::getTableForHash(hv_uint32_t tableHash) {
  return nullptr;
}

void Heavy_MIDItoSine::scheduleMessageForReceiver(hv_uint32_t receiverHash, HvMessage *m) {
  switch (receiverHash) {
    case 0xCE5CC65B: { // __hv_init
      mq_addMessageByTimestamp(&mq, m, 0, &cReceive_Z8715QWR_sendMessage);
      break;
    }
    case 0x67E37CA3: { // __hv_notein
      mq_addMessageByTimestamp(&mq, m, 0, &cReceive_bG1ryyjO_sendMessage);
      break;
    }
    case 0xEB9639BF: { // attack
      mq_addMessageByTimestamp(&mq, m, 0, &cReceive_QLcXcdn3_sendMessage);
      break;
    }
    default: return;
  }
}

int Heavy_MIDItoSine::getParameterInfo(int index, HvParameterInfo *info) {
  if (info != nullptr) {
    switch (index) {
      case 0: {
        info->name = "attack";
        info->hash = 0xEB9639BF;
        info->type = HvParameterType::HV_PARAM_TYPE_PARAMETER_IN;
        info->minVal = 0.0f;
        info->maxVal = 1.0f;
        info->defaultVal = 0.5f;
        break;
      }
      default: {
        info->name = "invalid parameter index";
        info->hash = 0;
        info->type = HvParameterType::HV_PARAM_TYPE_PARAMETER_IN;
        info->minVal = 0.0f;
        info->maxVal = 0.0f;
        info->defaultVal = 0.0f;
        break;
      }
    }
  }
  return 1;
}



/*
 * Send Function Implementations
 */


void Heavy_MIDItoSine::cBinop_fc4bEDg5_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  sVarf_onMessage(_c, &Context(_c)->sVarf_szvTjSWF, m);
}

void Heavy_MIDItoSine::cBinop_FDsP8ZDn_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_DIVIDE, 12.0f, 0, m, &cBinop_azdcpQWu_sendMessage);
}

void Heavy_MIDItoSine::cBinop_azdcpQWu_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_onMessage(_c, &Context(_c)->cBinop_PS1k9Bxh, HV_BINOP_POW, 1, m, &cBinop_PS1k9Bxh_sendMessage);
  cMsg_VdpezMkK_sendMessage(_c, 0, m);
}

void Heavy_MIDItoSine::cBinop_PS1k9Bxh_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_MULTIPLY, 440.0f, 0, m, &cBinop_fc4bEDg5_sendMessage);
}

void Heavy_MIDItoSine::cMsg_VdpezMkK_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *const n) {
  HvMessage *m = nullptr;
  m = HV_MESSAGE_ON_STACK(1);
  msg_init(m, 1, msg_getTimestamp(n));
  msg_setFloat(m, 0, 2.0f);
  cBinop_onMessage(_c, &Context(_c)->cBinop_PS1k9Bxh, HV_BINOP_POW, 0, m, &cBinop_PS1k9Bxh_sendMessage);
}

void Heavy_MIDItoSine::cSlice_3LYYOwbQ_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  switch (letIn) {
    case 0: {
      cBinop_k_onMessage(_c, NULL, HV_BINOP_ADD, 1.0f, 0, m, &cBinop_t8H9kiAw_sendMessage);
      break;
    }
    case 1: {
      break;
    }
    default: return;
  }
}

void Heavy_MIDItoSine::cSlice_Iap0L0qz_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  switch (letIn) {
    case 0: {
      cIf_onMessage(_c, &Context(_c)->cIf_mQxxEkiC, 0, m, &cIf_mQxxEkiC_sendMessage);
      cIf_onMessage(_c, &Context(_c)->cIf_2XnzFMv0, 0, m, &cIf_2XnzFMv0_sendMessage);
      break;
    }
    case 1: {
      break;
    }
    default: return;
  }
}

void Heavy_MIDItoSine::cSlice_ecdMuK9X_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  switch (letIn) {
    case 0: {
      cIf_onMessage(_c, &Context(_c)->cIf_cS78DeLY, 0, m, &cIf_cS78DeLY_sendMessage);
      cIf_onMessage(_c, &Context(_c)->cIf_8rljSKZv, 0, m, &cIf_8rljSKZv_sendMessage);
      break;
    }
    case 1: {
      break;
    }
    default: return;
  }
}

void Heavy_MIDItoSine::cVar_DRx2jdQF_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_GREATER_THAN, 0.0f, 0, m, &cBinop_pmLjT7xM_sendMessage);
  cIf_onMessage(_c, &Context(_c)->cIf_uhkb304t, 0, m, &cIf_uhkb304t_sendMessage);
}

void Heavy_MIDItoSine::cUnop_HavNg2Ev_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_EQ, 0.0f, 0, m, &cBinop_sYpnLQOx_sendMessage);
  cBinop_onMessage(_c, &Context(_c)->cBinop_Al2nJn8x, HV_BINOP_EQ, 1, m, &cBinop_Al2nJn8x_sendMessage);
}

void Heavy_MIDItoSine::cUnop_CVKnnrMv_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_EQ, 0.0f, 0, m, &cBinop_sYpnLQOx_sendMessage);
  cBinop_onMessage(_c, &Context(_c)->cBinop_Al2nJn8x, HV_BINOP_EQ, 1, m, &cBinop_Al2nJn8x_sendMessage);
}

void Heavy_MIDItoSine::cIf_uhkb304t_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  switch (letIn) {
    case 0: {
      cUnop_onMessage(_c, HV_UNOP_CEIL, m, &cUnop_CVKnnrMv_sendMessage);
      break;
    }
    case 1: {
      cUnop_onMessage(_c, HV_UNOP_FLOOR, m, &cUnop_HavNg2Ev_sendMessage);
      break;
    }
    default: return;
  }
}

void Heavy_MIDItoSine::cBinop_pmLjT7xM_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cIf_onMessage(_c, &Context(_c)->cIf_uhkb304t, 1, m, &cIf_uhkb304t_sendMessage);
}

void Heavy_MIDItoSine::cIf_2XnzFMv0_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  switch (letIn) {
    case 0: {
      break;
    }
    case 1: {
      cBinop_k_onMessage(_c, NULL, HV_BINOP_DIVIDE, 127.0f, 0, m, &cBinop_LvH79xvF_sendMessage);
      cPack_onMessage(_c, &Context(_c)->cPack_fTKTKIlx, 1, m, &cPack_fTKTKIlx_sendMessage);
      break;
    }
    default: return;
  }
}

void Heavy_MIDItoSine::cIf_8rljSKZv_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  switch (letIn) {
    case 0: {
      break;
    }
    case 1: {
      cBinop_k_onMessage(_c, NULL, HV_BINOP_SUBTRACT, 69.0f, 0, m, &cBinop_FDsP8ZDn_sendMessage);
      cBinop_k_onMessage(_c, NULL, HV_BINOP_ADD, 7.0f, 0, m, &cBinop_jPxxFXTY_sendMessage);
      cPack_onMessage(_c, &Context(_c)->cPack_fTKTKIlx, 0, m, &cPack_fTKTKIlx_sendMessage);
      break;
    }
    default: return;
  }
}

void Heavy_MIDItoSine::cIf_mQxxEkiC_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  switch (letIn) {
    case 0: {
      break;
    }
    case 1: {
      cBinop_k_onMessage(_c, NULL, HV_BINOP_DIVIDE, 127.0f, 0, m, &cBinop_LvH79xvF_sendMessage);
      cPack_onMessage(_c, &Context(_c)->cPack_fTKTKIlx, 1, m, &cPack_fTKTKIlx_sendMessage);
      break;
    }
    default: return;
  }
}

void Heavy_MIDItoSine::cIf_cS78DeLY_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  switch (letIn) {
    case 0: {
      break;
    }
    case 1: {
      cBinop_k_onMessage(_c, NULL, HV_BINOP_SUBTRACT, 69.0f, 0, m, &cBinop_FDsP8ZDn_sendMessage);
      cBinop_k_onMessage(_c, NULL, HV_BINOP_ADD, 7.0f, 0, m, &cBinop_jPxxFXTY_sendMessage);
      cPack_onMessage(_c, &Context(_c)->cPack_fTKTKIlx, 0, m, &cPack_fTKTKIlx_sendMessage);
      break;
    }
    default: return;
  }
}

void Heavy_MIDItoSine::cBinop_t8H9kiAw_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_onMessage(_c, &Context(_c)->cBinop_Al2nJn8x, HV_BINOP_EQ, 0, m, &cBinop_Al2nJn8x_sendMessage);
  cBinop_k_onMessage(_c, NULL, HV_BINOP_MAX, 1.0f, 0, m, &cBinop_fX614vem_sendMessage);
}

void Heavy_MIDItoSine::cBinop_sYpnLQOx_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cCast_onMessage(_c, HV_CAST_FLOAT, 0, m, &cCast_6pSbEJ5d_sendMessage);
  cCast_onMessage(_c, HV_CAST_FLOAT, 0, m, &cCast_t05lbi1b_sendMessage);
}

void Heavy_MIDItoSine::cBinop_Al2nJn8x_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cCast_onMessage(_c, HV_CAST_FLOAT, 0, m, &cCast_vrpYtwqg_sendMessage);
  cCast_onMessage(_c, HV_CAST_FLOAT, 0, m, &cCast_4zwZjZXG_sendMessage);
}

void Heavy_MIDItoSine::cCast_4zwZjZXG_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cIf_onMessage(_c, &Context(_c)->cIf_cS78DeLY, 1, m, &cIf_cS78DeLY_sendMessage);
}

void Heavy_MIDItoSine::cCast_vrpYtwqg_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cIf_onMessage(_c, &Context(_c)->cIf_2XnzFMv0, 1, m, &cIf_2XnzFMv0_sendMessage);
}

void Heavy_MIDItoSine::cCast_t05lbi1b_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cIf_onMessage(_c, &Context(_c)->cIf_8rljSKZv, 1, m, &cIf_8rljSKZv_sendMessage);
}

void Heavy_MIDItoSine::cCast_6pSbEJ5d_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cIf_onMessage(_c, &Context(_c)->cIf_mQxxEkiC, 1, m, &cIf_mQxxEkiC_sendMessage);
}

void Heavy_MIDItoSine::cBinop_fX614vem_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cVar_onMessage(_c, &Context(_c)->cVar_UXSVXBu0, 0, m, &cVar_UXSVXBu0_sendMessage);
}

void Heavy_MIDItoSine::cPack_fTKTKIlx_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cSend_QR7u7u6V_sendMessage(_c, 0, m);
}

void Heavy_MIDItoSine::cVar_UXSVXBu0_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_SUBTRACT, 1.0f, 0, m, &cBinop_rFDq2cFb_sendMessage);
}

void Heavy_MIDItoSine::cSend_QR7u7u6V_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  if (_c->getSendHook() != nullptr) _c->getSendHook()(_c, "__hv_noteout", 0xD1D4AC2, m);
}

void Heavy_MIDItoSine::cBinop_rFDq2cFb_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_MAX, 0.0f, 0, m, &cBinop_tWk8agcg_sendMessage);
}

void Heavy_MIDItoSine::cBinop_tWk8agcg_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cPack_onMessage(_c, &Context(_c)->cPack_fTKTKIlx, 2, m, &cPack_fTKTKIlx_sendMessage);
}

void Heavy_MIDItoSine::cBinop_LvH79xvF_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  sLine_onMessage(_c, &Context(_c)->sLine_IBB7VVsp, 0, m, NULL);
}

void Heavy_MIDItoSine::cBinop_jPxxFXTY_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cBinop_k_onMessage(_c, NULL, HV_BINOP_MOD_BIPOLAR, 127.0f, 0, m, &cBinop_ny4NYTNd_sendMessage);
}

void Heavy_MIDItoSine::cBinop_ny4NYTNd_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cPack_onMessage(_c, &Context(_c)->cPack_fTKTKIlx, 0, m, &cPack_fTKTKIlx_sendMessage);
}

void Heavy_MIDItoSine::cReceive_QLcXcdn3_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  sLine_onMessage(_c, &Context(_c)->sLine_IBB7VVsp, 1, m, NULL);
}

void Heavy_MIDItoSine::cReceive_Z8715QWR_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cVar_onMessage(_c, &Context(_c)->cVar_DRx2jdQF, 0, m, &cVar_DRx2jdQF_sendMessage);
  cVar_onMessage(_c, &Context(_c)->cVar_UXSVXBu0, 0, m, &cVar_UXSVXBu0_sendMessage);
}

void Heavy_MIDItoSine::cReceive_bG1ryyjO_sendMessage(HeavyContextInterface *_c, int letIn, const HvMessage *m) {
  cSlice_onMessage(_c, &Context(_c)->cSlice_3LYYOwbQ, 0, m, &cSlice_3LYYOwbQ_sendMessage);
  cSlice_onMessage(_c, &Context(_c)->cSlice_Iap0L0qz, 0, m, &cSlice_Iap0L0qz_sendMessage);
  cSlice_onMessage(_c, &Context(_c)->cSlice_ecdMuK9X, 0, m, &cSlice_ecdMuK9X_sendMessage);
}




/*
 * Context Process Implementation
 */

int Heavy_MIDItoSine::process(float **inputBuffers, float **outputBuffers, int n) {
  while (hLp_hasData(&inQueue)) {
    hv_uint32_t numBytes = 0;
    ReceiverMessagePair *p = reinterpret_cast<ReceiverMessagePair *>(hLp_getReadBuffer(&inQueue, &numBytes));
    hv_assert(numBytes >= sizeof(ReceiverMessagePair));
    scheduleMessageForReceiver(p->receiverHash, &p->msg);
    hLp_consume(&inQueue);
  }

  sendBangToReceiver(0xDD21C0EB); // send to __hv_bang~ on next cycle
  const int n4 = n & ~HV_N_SIMD_MASK; // ensure that the block size is a multiple of HV_N_SIMD

  // temporary signal vars
  hv_bufferf_t Bf0, Bf1, Bf2, Bf3, Bf4;

  // input and output vars
  hv_bufferf_t O0, O1;

  // declare and init the zero buffer
  hv_bufferf_t ZERO; __hv_zero_f(VOf(ZERO));

  hv_uint32_t nextBlock = blockStartTimestamp;
  for (int n = 0; n < n4; n += HV_N_SIMD) {

    // process all of the messages for this block
    nextBlock += HV_N_SIMD;
    while (mq_hasMessageBefore(&mq, nextBlock)) {
      MessageNode *const node = mq_peek(&mq);
      node->sendMessage(this, node->let, node->m);
      mq_pop(&mq);
    }

    

    // zero output buffers
    __hv_zero_f(VOf(O0));
    __hv_zero_f(VOf(O1));

    // process all signal functions
    __hv_varread_f(&sVarf_szvTjSWF, VOf(Bf0));
    __hv_phasor_f(&sPhasor_8uOqGC8t, VIf(Bf0), VOf(Bf0));
    __hv_var_k_f(VOf(Bf1), 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f);
    __hv_sub_f(VIf(Bf0), VIf(Bf1), VOf(Bf1));
    __hv_abs_f(VIf(Bf1), VOf(Bf1));
    __hv_var_k_f(VOf(Bf0), 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f);
    __hv_sub_f(VIf(Bf1), VIf(Bf0), VOf(Bf0));
    __hv_var_k_f(VOf(Bf1), 6.283185307179586f, 6.283185307179586f, 6.283185307179586f, 6.283185307179586f, 6.283185307179586f, 6.283185307179586f, 6.283185307179586f, 6.283185307179586f);
    __hv_mul_f(VIf(Bf0), VIf(Bf1), VOf(Bf1));
    __hv_mul_f(VIf(Bf1), VIf(Bf1), VOf(Bf0));
    __hv_mul_f(VIf(Bf1), VIf(Bf0), VOf(Bf2));
    __hv_mul_f(VIf(Bf2), VIf(Bf0), VOf(Bf0));
    __hv_var_k_f(VOf(Bf3), 0.007833333333333f, 0.007833333333333f, 0.007833333333333f, 0.007833333333333f, 0.007833333333333f, 0.007833333333333f, 0.007833333333333f, 0.007833333333333f);
    __hv_var_k_f(VOf(Bf4), -0.166666666666667f, -0.166666666666667f, -0.166666666666667f, -0.166666666666667f, -0.166666666666667f, -0.166666666666667f, -0.166666666666667f, -0.166666666666667f);
    __hv_fma_f(VIf(Bf2), VIf(Bf4), VIf(Bf1), VOf(Bf1));
    __hv_fma_f(VIf(Bf0), VIf(Bf3), VIf(Bf1), VOf(Bf1));
    __hv_line_f(&sLine_IBB7VVsp, VOf(Bf3));
    __hv_mul_f(VIf(Bf1), VIf(Bf3), VOf(Bf3));
    __hv_add_f(VIf(Bf3), VIf(O1), VOf(O1));
    __hv_add_f(VIf(Bf3), VIf(O0), VOf(O0));

    // save output vars to output buffer
    __hv_store_f(outputBuffers[0]+n, VIf(O0));
    __hv_store_f(outputBuffers[1]+n, VIf(O1));
  }

  blockStartTimestamp = nextBlock;

  return n4; // return the number of frames processed

}

int Heavy_MIDItoSine::processInline(float *inputBuffers, float *outputBuffers, int n4) {
  hv_assert(!(n4 & HV_N_SIMD_MASK)); // ensure that n4 is a multiple of HV_N_SIMD

  // define the heavy input buffer for 0 channel(s)
  float **const bIn = NULL;

  // define the heavy output buffer for 2 channel(s)
  float **const bOut = reinterpret_cast<float **>(hv_alloca(2*sizeof(float *)));
  bOut[0] = outputBuffers+(0*n4);
  bOut[1] = outputBuffers+(1*n4);

  int n = process(bIn, bOut, n4);
  return n;
}

int Heavy_MIDItoSine::processInlineInterleaved(float *inputBuffers, float *outputBuffers, int n4) {
  hv_assert(n4 & ~HV_N_SIMD_MASK); // ensure that n4 is a multiple of HV_N_SIMD

  // define the heavy input buffer for 0 channel(s), uninterleave
  float *const bIn = NULL;

  // define the heavy output buffer for 2 channel(s)
  float *const bOut = reinterpret_cast<float *>(hv_alloca(2*n4*sizeof(float)));

  int n = processInline(bIn, bOut, n4);

  // interleave the heavy output into the output buffer
  #if HV_SIMD_AVX
  for (int i = 0, j = 0; j < n4; j += 8, i += 16) {
    __m256 x = _mm256_load_ps(bOut+j);    // LLLLLLLL
    __m256 y = _mm256_load_ps(bOut+n4+j); // RRRRRRRR
    __m256 a = _mm256_unpacklo_ps(x, y);  // LRLRLRLR
    __m256 b = _mm256_unpackhi_ps(x, y);  // LRLRLRLR
    _mm256_store_ps(outputBuffers+i, a);
    _mm256_store_ps(outputBuffers+8+i, b);
  }
  #elif HV_SIMD_SSE
  for (int i = 0, j = 0; j < n4; j += 4, i += 8) {
    __m128 x = _mm_load_ps(bOut+j);    // LLLL
    __m128 y = _mm_load_ps(bOut+n4+j); // RRRR
    __m128 a = _mm_unpacklo_ps(x, y);  // LRLR
    __m128 b = _mm_unpackhi_ps(x, y);  // LRLR
    _mm_store_ps(outputBuffers+i, a);
    _mm_store_ps(outputBuffers+4+i, b);
  }
  #elif HV_SIMD_NEON
  // https://community.arm.com/groups/processors/blog/2012/03/13/coding-for-neon--part-5-rearranging-vectors
  for (int i = 0, j = 0; j < n4; j += 4, i += 8) {
    float32x4_t x = vld1q_f32(bOut+j);
    float32x4_t y = vld1q_f32(bOut+n4+j);
    float32x4x2_t z = {x, y};
    vst2q_f32(outputBuffers+i, z); // interleave and store
  }
  #else // HV_SIMD_NONE
  for (int i = 0; i < 2; ++i) {
    for (int j = 0; j < n4; ++j) {
      outputBuffers[i+2*j] = bOut[i*n4+j];
    }
  }
  #endif

  return n;
}
