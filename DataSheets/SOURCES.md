# 데이터시트 출처

받은 날짜: 2026-12-17. 무엇을 확인하는 데 쓰는지는 `docs/hardware-config.md`의 "문서로 확인할 항목"을 본다.

| 파일 | 문서·판 | 출처 |
|---|---|---|
| `STM32F446RE_datasheet_DS10693.pdf` | STM32F446xC/E 데이터시트 DS10693 Rev 11 | ST 공식 https://www.st.com/resource/en/datasheet/stm32f446re.pdf |
| `RM0390_STM32F446_reference_manual.pdf` | RM0390 레퍼런스 매뉴얼 Rev 9 (2026-02) | ST 공식 https://www.st.com/resource/en/reference_manual/rm0390-stm32f446xx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf |
| `UM1724_Nucleo64_user_manual.pdf` | UM1724 Nucleo-64 사용자 매뉴얼 Rev 17 (2025-09) | ST 공식 https://www.st.com/resource/en/user_manual/um1724-stm32-nucleo64-boards-mb1136-stmicroelectronics.pdf |
| `RPLIDAR_C1_datasheet_v1.1.pdf` | Slamtec RPLIDAR C1 데이터시트 rev 1.1 (2024-03-12) | 유통사 사본 https://cdn.shopify.com/s/files/1/0058/3145/8904/files/SLAMTEC_rplidar_datasheet_C1_v1.1_en.pdf |
| `RPLIDAR_C1_user_manual_v1.0.pdf` | Slamtec RPLIDAR C1 개발 키트 사용자 매뉴얼 rev 1.0 (2023-10-13) | Waveshare 사본 https://files.waveshare.com/wiki/RPLIDAR-C1/SLAMTEC_rplidarkit_usermanual_C1_v1.0_en.pdf |
| `RPLIDAR_protocol_LR001_rev2.8.pdf` | Slamtec LR001 통신 프로토콜 rev 2.8 (2023-10-16, C1 포함) | DFRobot 사본 https://dfimg.dfrobot.com/95a9cd2bec674008b039ef43bcd5638e/wikien/38b3cc7a993b3f5c1629ba71e63ae6a1.pdf |
| `BTS7960_datasheet_rev1.1.pdf` | Infineon BTS7960 데이터시트 Rev 1.1 (2004-12, 단종 부품) | Infineon 공식 https://www.infineon.com/dgdl/Infineon-BTS7960-DS-v01_01-en.pdf |
| `PGM57-63105E_spec_motorbank.jpg` | PGM57-63105E 상품 상세 이미지: 감속비별 토크·속도·전류 표, 치수도, 홀센서 결선도 (이미지 2026-07-09 작성) | 모터뱅크 상품 페이지 https://www.motorbank.kr/goods/goods_view.php?goodsNo=1000036664 |
| `MG996R_360_info_sheet.pdf` | MG996R 360° 판매처 정보 시트 (독일어, 2쪽) | Roboter-Bausatz https://www.roboter-bausatz.de/datasheet/RBS17849.pdf |

## 못 구한 문서
- PGM57-63105E: 제조사 PDF 사양서는 없고, 판매처 상품 상세 이미지만 있다(위 표).
- MG996R: TowerPro 공식 360° 데이터시트는 없다. 정지 펄스는 실측으로 정한다.
- Slamtec 공식 사이트의 직접 링크는 찾지 못해 Slamtec 문서는 유통사 사본을 받았다. 유통사가 배포한 사본이라 Slamtec 원본과 판이 같은지는 확인하지 않았다.

## 모터뱅크 자료 묶음 (zip 4개, git 제외)
사용자가 2026-12-17에 넣은 모터뱅크 전체 제품 자료다: `3D자료`(파일 406개, 그중 STEP 314개, 447MB), `사용설명서`(파일 180개, 그중 PDF 172개), `제품인증서`(23개), `프로그램`(드라이버 설정 툴 6개). 파일 이름으로 찾아보니 PGM57-63105E 전용 자료는 없고, 비슷한 것은 3D자료 안의 PGM60·PGM50 STEP과 사용설명서 안의 PGM32 사양서다. 용량이 커서 `.gitignore`로 git에서 뺐다.
