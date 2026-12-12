/*=========================================================================

  Program: GDCM (Grassroots DICOM). A DICOM library

  Copyright (c) 2006-2011 Mathieu Malaterre
  All rights reserved.
  See Copyright.txt or http://gdcm.sourceforge.net/Copyright.html for details.

     This software is distributed WITHOUT ANY WARRANTY; without even
     the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
     PURPOSE.  See the above copyright notice for more information.

=========================================================================*/
#include "gdcmTransferSyntax.h"

#include <cstring>

static const int losslylosslessarray[][3] = {
    {0, 1, 1},  //    ImplicitVRLittleEndian = 0,
    {0, 1, 1},  //    ImplicitVRBigEndianPrivateGE,
    {0, 1, 1},  //    ExplicitVRLittleEndian,
    {0, 1, 1},  //    DeflatedExplicitVRLittleEndian,
    {0, 1, 1},  //    ExplicitVRBigEndian,
    {1, 0, 1},  //    JPEGBaselineProcess1,
    {1, 0, 1},  //    JPEGExtendedProcess2_4,
    {1, 0, 1},  //    JPEGExtendedProcess3_5,
    {1, 0, 1},  //    JPEGSpectralSelectionProcess6_8,
    {1, 0, 1},  //    JPEGFullProgressionProcess10_12,
    {0, 1, 0},  //    JPEGLosslessProcess14,
    {0, 1, 0},  //    JPEGLosslessProcess14_1,
    {0, 1, 0},  //    JPEGLSLossless,
    {1, 1, 1},  //    JPEGLSNearLossless,
    {0, 1, 0},  //    JPEG2000Lossless,
    {1, 1, 1},  //    JPEG2000,
    {0, 1, 0},  //    JPEG2000Part2Lossless,
    {1, 1, 1},  //    JPEG2000Part2,
    {0, 1, 0},  //    RLELossless,
    {1, 0, 1},  //    MPEG2MainProfile,
    {0, 1, 1},  //    ImplicitVRBigEndianACRNEMA,
    {0, 1, 1},  //    WeirdPapryus,
    {0, 1, 1},  //    CT_private_ELE,
    {1, 1, 1},  //    JPIPReferenced
    {1, 0, 1},  //    MPEG2MainProfileHighLevel
    {1, 0, 1},  //    MPEG4AVCH264HighProfileLevel4_1
    {1, 0, 1},  //    MPEG4AVCH264BDcompatibleHighProfileLevel4_1
    {0, 1, 0},  //    HTJ2KLossless
    {0, 1, 0},  //    HTJ2KRPCLLossless
    {1, 0, 1},  //    HTJ2K
    {0, 1, 0},  //    DeflatedImageFrameCompression
    {0, 1, 0},  //    EncapsulatedUncompressedExplicitVRLittleEndian
};

static int TestTransferSyntaxAll() {
  const int count = sizeof(losslylosslessarray) / sizeof(*losslylosslessarray);
  if (count != gdcm::TransferSyntax::TS_END) {
    std::cerr << "Expected properties for every transfer syntax" << std::endl;
    return 1;
  }

  for (int i = 0; i < count; ++i) {
    gdcm::TransferSyntax ts = (gdcm::TransferSyntax::TSType)i;
    const int *ll = losslylosslessarray[i];
    if (ts.IsLossy() != (ll[0] != 0)) {
      std::cerr << "IsLossy failed for " << ts << std::endl;
      return 1;
    }
    if (ts.IsLossless() != (ll[1] != 0)) {
      std::cerr << "IsLossless failed for " << ts << std::endl;
      return 1;
    }
    if (ts.CanStoreLossy() != (ll[2] != 0)) {
      std::cerr << "CanStoreLossy failed for " << ts << std::endl;
      return 1;
    }
  }
  return 0;
}

int TestTransferSyntax(int argc, char *argv[]) {
  (void)argc;
  (void)argv;
  if (TestTransferSyntaxAll()) {
    return 1;
  }

  const char uid[] = "1.2.840.10008.1.2.1.98";
  gdcm::TransferSyntax ts = gdcm::TransferSyntax::GetTSType(uid);
  if (ts !=
      gdcm::TransferSyntax::EncapsulatedUncompressedExplicitVRLittleEndian) {
    std::cerr << "GetTSType failed for " << uid << std::endl;
    return 1;
  }
  const char *tsuid = ts.GetString();
  if (!tsuid || std::strcmp(tsuid, uid) != 0) {
    std::cerr << "GetString failed for " << uid << std::endl;
    return 1;
  }
  if (!ts.IsExplicit() || !ts.IsEncapsulated()) {
    std::cerr << "Expected an explicit encapsulated transfer syntax for " << uid
              << std::endl;
    return 1;
  }

  return 0;
}
