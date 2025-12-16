/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   EcoVFB1 First Fit Test
 * </сводка>
 *
 * <описание>
 *   Тест корректности алгоритма распределения памяти First Fit
 *   Используется IEcoVBIOS1Video (как в эталонных примерах)
 * </описание>
 *
 */

/* Eco OS */
#include "IEcoSystem1.h"
#include "IdEcoMemoryManager1.h"
#include "IdEcoMemoryManager1Lab.h"
#include "IdEcoInterfaceBus1.h"
#include "IEcoInterfaceBus1MemExt.h"
#include "IdEcoIPCCMailbox1.h"
#include "IdEcoVFB1.h"
#include "IEcoVBIOS1Video.h"

/* Начало свободного участка памяти */
extern char_t __heap_start__;

/*
 * <сводка>
 *   Функция EcoMain
 * </сводка>
 *
 * <описание>
 *   Точка входа. Проверка алгоритма First Fit
 * </описание>
 *
 */
int16_t EcoMain(IEcoUnknown* pIUnk) {
    int16_t result = -1;

    /* Интерфейсы */
    IEcoInterfaceBus1* pIBus = 0;
    IEcoMemoryAllocator1* pIMem = 0;
    IEcoMemoryManager1* pIMemMgr = 0;
    IEcoInterfaceBus1MemExt* pIMemExt = 0;
    IEcoVFB1* pIVFB = 0;
    IEcoVBIOS1Video* pIVideo = 0;
    ECO_VFB_1_SCREEN_MODE screenMode = {0};

    /* Память */
    char_t* A = 0;
    char_t* B = 0;
    char_t* C = 0;
    char_t* D = 0;

    /* Создание интерфейсной шины */
    result = GetIEcoComponentFactoryPtr_00000000000000000000000042757331
        ->pVTbl->Alloc(
            GetIEcoComponentFactoryPtr_00000000000000000000000042757331,
            0,
            0,
            &IID_IEcoInterfaceBus1,
            (void**)&pIBus
        );
    if (result != 0 || pIBus == 0) {
        goto Release;
    }

    /* Регистрация менеджера памяти */
    pIBus->pVTbl->RegisterComponent(
        pIBus,
        &CID_EcoMemoryManager1,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_0000000000000000000000004D656D31
    );

    pIBus->pVTbl->RegisterComponent(
        pIBus,
        &CID_EcoMemoryManager1Lab,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_81589BFED0B84B1194524BEE623E1838
    );

    /* Mailbox */
    pIBus->pVTbl->RegisterComponent(
        pIBus,
        &CID_EcoIPCCMailbox1,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_F10BC39A4F2143CF8A1E104650A2C302
    );

    /* Расширение шины */
    result = pIBus->pVTbl->QueryInterface(
        pIBus,
        &IID_IEcoInterfaceBus1MemExt,
        (void**)&pIMemExt
    );
    if (result == 0 && pIMemExt != 0) {
        pIMemExt->pVTbl->set_Manager(pIMemExt, &CID_EcoMemoryManager1Lab);
        pIMemExt->pVTbl->set_ExpandPool(pIMemExt, 1);
    }

    /* Получение менеджера памяти */
    result = pIBus->pVTbl->QueryComponent(
        pIBus,
        &CID_EcoMemoryManager1Lab,
        0,
        &IID_IEcoMemoryManager1,
        (void**)&pIMemMgr
    );
    if (result != 0 || pIMemMgr == 0) {
        goto Release;
    }

    /* Инициализация памяти (512 КБ) */
    pIMemMgr->pVTbl->Init(pIMemMgr, &__heap_start__, 0x080000);

    /* Регистрация VFB */
    pIBus->pVTbl->RegisterComponent(
        pIBus,
        &CID_EcoVFB1,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_939B1DCDB6404F7D9C072291AF252188
    );

    result = pIBus->pVTbl->QueryComponent(
        pIBus,
        &CID_EcoVFB1,
        0,
        &IID_IEcoVFB1,
        (void**)&pIVFB
    );
    if (result != 0 || pIVFB == 0) {
        goto Release;
    }

    /* Создание видеорежима */
    pIVFB->pVTbl->get_Mode(pIVFB, &screenMode);
    pIVFB->pVTbl->Create(pIVFB, 0, 0, screenMode.Width, screenMode.Height);

    result = pIVFB->pVTbl->QueryInterface(
        pIVFB,
        &IID_IEcoVBIOS1Video,
        (void**)&pIVideo
    );
    if (result != 0 || pIVideo == 0) {
        goto Release;
    }

    /* Заголовок */
    pIVideo->pVTbl->WriteString(
        pIVideo, 0, 0, 0, 1,
        CHARACTER_ATTRIBUTE_FORE_COLOR_YELLOW,
        "FIRST FIT TEST", 14
    );

    /* Получение аллокатора */
    result = pIMemMgr->pVTbl->QueryInterface(
        pIMemMgr,
        &IID_IEcoMemoryAllocator1,
        (void**)&pIMem
    );
    if (result != 0 || pIMem == 0) {
        goto Release;
    }

    /* A */
    A = (char_t*)pIMem->pVTbl->Alloc(pIMem, 100);
    pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, 3,
        CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN,
        "A = Alloc(100)", 14);

    /* B */
    B = (char_t*)pIMem->pVTbl->Alloc(pIMem, 200);
    pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, 4,
        CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN,
        "B = Alloc(200)", 14);

    /* C */
    C = (char_t*)pIMem->pVTbl->Alloc(pIMem, 300);
    pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, 5,
        CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN,
        "C = Alloc(300)", 14);

    /* Free B */
    pIMem->pVTbl->Free(pIMem, B);
    pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, 6,
        CHARACTER_ATTRIBUTE_FORE_COLOR_YELLOW,
        "Free(B)", 7);

    /* D должен попасть на место B */
    D = (char_t*)pIMem->pVTbl->Alloc(pIMem, 150);
    pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, 7,
        CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN,
        "D = Alloc(150)", 14);

    if (D == B) {
        pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, 9,
            CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN,
            "FIRST FIT OK", 12);
    }
    else {
        pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, 9,
            CHARACTER_ATTRIBUTE_FORE_COLOR_RED,
            "FIRST FIT FAIL", 14);
    }

    while (1) {
        asm volatile ("NOP\n\t" ::: "memory");
    }

Release:
    if (pIMem != 0) {
        pIMem->pVTbl->Release(pIMem);
    }
    if (pIVideo != 0) {
        pIVideo->pVTbl->Release(pIVideo);
    }
    if (pIVFB != 0) {
        pIVFB->pVTbl->Release(pIVFB);
    }
    if (pIBus != 0) {
        pIBus->pVTbl->Release(pIBus);
    }

    return result;
}
