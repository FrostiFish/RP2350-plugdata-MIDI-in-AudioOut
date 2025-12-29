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
#include "HvMath.h"
#include "HvControlUnop.h"
#include "HvSignalLine.h"
#include "HvControlVar.h"
#include "HvControlBinop.h"
#include "HvControlCast.h"
#include "HvSignalPhasor.h"
#include "HvSignalVar.h"
#include "HvControlSlice.h"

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

 private:
  HvTable *getTableForHash(hv_uint32_t tableHash) override;
  void scheduleMessageForReceiver(hv_uint32_t receiverHash, HvMessage *m) override;

  // static sendMessage functions
  static void cBinop_bMyLweQV_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_bdOjkvPi_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_1QTd0yVm_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_HxoYRxjv_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cMsg_e69FxN2X_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cSlice_iRYrqKx7_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cSlice_bT2lO7GI_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cSlice_uxRKmGpB_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cVar_DAlTu30r_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cUnop_6mOOWhmc_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cUnop_7Vl2VCgP_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cIf_FtA6gjfM_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_WiI1CNs2_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cIf_QWPuJuv9_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cIf_p5t55cRY_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cIf_zYIziIzh_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cIf_fOFK6QbH_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_dlQsWuCl_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_jNEd8ecZ_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_36RIJqp0_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_bDbTSY3X_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_3Eav2fY4_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_K3XzHvMK_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cCast_7sHArgxj_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_iuLQfZVh_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cVar_uNuvNeCi_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cBinop_BPx5O6si_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cReceive_FpkGswQF_sendMessage(HeavyContextInterface *, int, const HvMessage *);
  static void cReceive_aiFJoySz_sendMessage(HeavyContextInterface *, int, const HvMessage *);

  // objects
  SignalPhasor sPhasor_k86k0a81;
  SignalLine sLine_NRLffhYD;
  ControlBinop cBinop_bMyLweQV;
  ControlBinop cBinop_bdOjkvPi;
  ControlBinop cBinop_1QTd0yVm;
  ControlBinop cBinop_HxoYRxjv;
  ControlSlice cSlice_iRYrqKx7;
  ControlSlice cSlice_bT2lO7GI;
  ControlSlice cSlice_uxRKmGpB;
  ControlVar cVar_DAlTu30r;
  ControlIf cIf_FtA6gjfM;
  ControlBinop cBinop_WiI1CNs2;
  ControlIf cIf_QWPuJuv9;
  ControlIf cIf_p5t55cRY;
  ControlIf cIf_zYIziIzh;
  ControlIf cIf_fOFK6QbH;
  ControlBinop cBinop_dlQsWuCl;
  ControlBinop cBinop_jNEd8ecZ;
  ControlBinop cBinop_36RIJqp0;
  ControlBinop cBinop_iuLQfZVh;
  SignalVarf sVarf_uoecS2az;
  ControlVar cVar_uNuvNeCi;
  ControlBinop cBinop_BPx5O6si;
};

#endif // _HEAVY_CONTEXT_MIDITOSINE_HPP_
