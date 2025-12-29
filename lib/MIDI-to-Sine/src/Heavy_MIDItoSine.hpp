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

#ifndef _HEAVY_CONTEXT_MIDITOSINE_HPP_
#define _HEAVY_CONTEXT_MIDITOSINE_HPP_

// object includes
#include "HeavyContext.hpp"
#include "HvControlIf.h"
#include "HvSignalVar.h"
#include "HvSignalPhasor.h"
#include "HvControlUnop.h"
#include "HvControlCast.h"
#include "HvControlBinop.h"
#include "HvControlSlice.h"
#include "HvControlVar.h"
#include "HvControlPack.h"
#include "HvMath.h"
#include "HvSignalLine.h"

class Heavy_MIDItoSine : public HeavyContext {

 public:
  Heavy_MIDItoSine(double sampleRate, int poolKb=10, int inQueueKb=2, int outQueueKb=0);
  ~Heavy_MIDItoSine();

  const char *getName() override { return "MIDItoSine"; }
  int getNumInputChannels() override { return 0; }
  int getNumOutputChannels() override { return 2; }

  int process(float **inputBuffers, float **outputBuffer, int n) override;
  int processInline(float *inputBuffers, float *outputBuffer, int n) override;
  int processInlineInterleaved(float *inputBuffers, float *outputBuffer, int n) override;

  int getParameterInfo(int index, HvParameterInfo *info) override;
  struct Parameter {
    struct In {
      enum ParameterIn : hv_uint32_t {
        ATTACK = 0xEB9639BF, // attack
      };
    };
  };

 private:
  HvTable *getTableForHash(hv_uint32_t tableHash) override;
  void scheduleMessageForReceiver(hv_uint32_t receiverHash, HvMessage *m) override;

  // static sendMessage functions
  static void cBinop_fc4bEDg5_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_FDsP8ZDn_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_azdcpQWu_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_PS1k9Bxh_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cMsg_VdpezMkK_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cSlice_3LYYOwbQ_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cSlice_Iap0L0qz_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cSlice_ecdMuK9X_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cVar_DRx2jdQF_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cUnop_HavNg2Ev_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cUnop_CVKnnrMv_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cIf_uhkb304t_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_pmLjT7xM_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cIf_2XnzFMv0_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cIf_8rljSKZv_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cIf_mQxxEkiC_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cIf_cS78DeLY_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_t8H9kiAw_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_sYpnLQOx_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_Al2nJn8x_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_4zwZjZXG_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_vrpYtwqg_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_t05lbi1b_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_6pSbEJ5d_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_fX614vem_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cPack_fTKTKIlx_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cVar_UXSVXBu0_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cSend_QR7u7u6V_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_rFDq2cFb_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_tWk8agcg_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_LvH79xvF_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_jPxxFXTY_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_ny4NYTNd_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cReceive_QLcXcdn3_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cReceive_Z8715QWR_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cReceive_bG1ryyjO_sendMessage(HeavyContextInterface *, int, const HvMessage *);

  // objects
  SignalPhasor sPhasor_8uOqGC8t;
  SignalLine sLine_IBB7VVsp;
  ControlBinop cBinop_fc4bEDg5;
  ControlBinop cBinop_FDsP8ZDn;
  ControlBinop cBinop_azdcpQWu;
  ControlBinop cBinop_PS1k9Bxh;
  ControlSlice cSlice_3LYYOwbQ;
  ControlSlice cSlice_Iap0L0qz;
  ControlSlice cSlice_ecdMuK9X;
  ControlVar cVar_DRx2jdQF;
  ControlIf cIf_uhkb304t;
  ControlBinop cBinop_pmLjT7xM;
  ControlIf cIf_2XnzFMv0;
  ControlIf cIf_8rljSKZv;
  ControlIf cIf_mQxxEkiC;
  ControlIf cIf_cS78DeLY;
  ControlBinop cBinop_t8H9kiAw;
  ControlBinop cBinop_sYpnLQOx;
  ControlBinop cBinop_Al2nJn8x;
  ControlBinop cBinop_fX614vem;
  SignalVarf sVarf_szvTjSWF;
  ControlPack cPack_fTKTKIlx;
  ControlVar cVar_UXSVXBu0;
  ControlBinop cBinop_rFDq2cFb;
  ControlBinop cBinop_tWk8agcg;
  ControlBinop cBinop_LvH79xvF;
  ControlBinop cBinop_jPxxFXTY;
};

#endif // _HEAVY_CONTEXT_MIDITOSINE_HPP_
