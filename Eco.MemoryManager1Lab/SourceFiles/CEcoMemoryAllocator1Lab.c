/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   IEcoMemoryAllocator1
 * </сводка>
 *
 * <описание>
 *   Данный исходный код описывает реализацию интерфейсов IEcoMemoryAllocator1
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2016 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#include "IEcoSystem1.h"
#include "CEcoMemoryManager1Lab.h"

LabMemoryBlock* firstNotAllocated(LabMemoryBlock* reservedStart, size_t count) {
    for (size_t i = 0; i < count; ++i) {
        if (reservedStart[i].allocated == 0) {
            return &reservedStart[i];
        }
    }
    return NULL;
}

void configureBlock(
    LabMemoryBlock* block,
    char_t* start,
    size_t size,
    LabMemoryBlock* prev,
    LabMemoryBlock* next
) {
    block->allocated = 1;
    block->startPtr = start;
    block->endPtr   = start + size;
    block->prev     = prev;
    block->next     = next;
}

/* Функция для First Fit */
void* allocFirstFit(
    size_t size,
    LabMemoryBlock** listStartPtr,
    LabMemoryBlock* reserved,
    size_t blockCount,
    char* heapStart,
    const char* heapEnd
) {
    LabMemoryBlock* listStart = *listStartPtr;
    LabMemoryBlock* newBlock;
    LabMemoryBlock* current;

    /* Пустой список — выделяем в начале кучи */
    if (listStart == NULL) {
        if ((size_t)(heapEnd - heapStart) < size) {
            return NULL;
        }

        newBlock = firstNotAllocated(reserved, blockCount);
        if (newBlock == NULL) {
            return NULL;
        }

        configureBlock(newBlock, heapStart, size, NULL, NULL);
        *listStartPtr = newBlock;
        return newBlock->startPtr;
    }

    /* Проверяем место до первого блока */
    if ((size_t)(listStart->startPtr - heapStart) >= size) {
        newBlock = firstNotAllocated(reserved, blockCount);
        if (newBlock == NULL) {
            return NULL;
        }

        configureBlock(newBlock, heapStart, size, NULL, listStart);
        listStart->prev = newBlock;
        *listStartPtr = newBlock;
        return newBlock->startPtr;
    }

    /* Ищем место между блоками */
    current = listStart;
    while (current != NULL) {
        LabMemoryBlock* next = current->next;

        if (next != NULL) {
            size_t gap = (size_t)(next->startPtr - current->endPtr);
            if (gap >= size) {
                newBlock = firstNotAllocated(reserved, blockCount);
                if (newBlock == NULL) {
                    return NULL;
                }

                configureBlock(newBlock, current->endPtr, size, current, next);
                current->next = newBlock;
                next->prev = newBlock;
                return newBlock->startPtr;
            }
        } else {
            /* Последний блок — проверяем конец кучи */
            if ((size_t)(heapEnd - current->endPtr) >= size) {
                newBlock = firstNotAllocated(reserved, blockCount);
                if (newBlock == NULL) {
                    return NULL;
                }

                configureBlock(newBlock, current->endPtr, size, current, NULL);
                current->next = newBlock;
                return newBlock->startPtr;
            }
        }

        current = current->next;
    }

    return NULL;
}

void freeBlock(const char_t* ptr, LabMemoryBlock** listStartPtr) {
    LabMemoryBlock* current = *listStartPtr;

    if (current == NULL || ptr == NULL) {
        return;
    }

    while (current != NULL) {
        if (current->startPtr == ptr) {
            /* Удаляем из списка */
            if (current->prev != NULL) {
                current->prev->next = current->next;
            } else {
                /* Освобождаем первый блок */
                *listStartPtr = current->next;
            }

            if (current->next != NULL) {
                current->next->prev = current->prev;
            }

            /* Чистим блок */
            current->allocated = 0;
            current->prev = NULL;
            current->next = NULL;
            current->startPtr = NULL;
            current->endPtr = NULL;
            return;
        }
        current = current->next;
    }
}
/*
 *
 * <сводка>
 *   Функция QueryInterface
 * </сводка>
 *
 * <описание>
 *   Функция QueryInterface для интерфейса IEcoMemoryAllocator1
 * </описание>
 *
 */
int16_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_QueryInterface(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ const UGUID* riid, /* out */ voidptr_t* ppv) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));

    if (me == 0 || ppv == 0) {
        return -1;
    }

    /* Проверка и получение запрошенного интерфейса */
    if ( IsEqualUGUID(riid, &IID_IEcoMemoryManager1) ) {
        *ppv = &pCMe->m_pVTblIMgr;
        pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoMemoryAllocator1) ) {
        *ppv = &pCMe->m_pVTblIMem;
        pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoVirtualMemory1) ) {
        *ppv = &pCMe->m_pVTblIVirtual;
        pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoUnknown) ) {
        *ppv = &pCMe->m_pVTblIMgr;
        pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
    }
    else {
        *ppv = 0;
        return -1;
    }

    return 0;
}

/*
 *
 * <сводка>
 *   Функция AddRef
 * </сводка>
 *
 * <описание>
 *   Функция AddRef для интерфейса IEcoMemoryAllocator1
 * </описание>
 *
 */
uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_AddRef(/* in */ IEcoMemoryAllocator1Ptr_t me) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));

    if (me == 0 ) {
        return -1;
    }

    return ++pCMe->m_cRef;
}

/*
 *
 * <сводка>
 *   Функция Release
 * </сводка>
 *
 * <описание>
 *   Функция Release для интерфейса IEcoMemoryAllocator1
 * </описание>
 *
 */
uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Release(/* in */ IEcoMemoryAllocator1Ptr_t me) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));

    if (me == 0 ) {
        return -1;
    }

    /* Уменьшение счетчика ссылок на компонент */
    --pCMe->m_cRef;

    /* В случае обнуления счетчика, освобождение данных экземпляра */
    if ( pCMe->m_cRef == 0 ) {
        deleteCEcoMemoryManager1Lab_623E1838((IEcoMemoryManager1*)pCMe);
        return 0;
    }
    return pCMe->m_cRef;
}

/*
 *
 * <сводка>
 *   Функция Alloc
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Alloc(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ uint32_t size) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));

    /* Для First Fit игнорируем pCMe->lastAllocated и всегда начинаем с начала */
    return allocFirstFit(size, &(pCMe->listStart), pCMe->reservedStart, 
                         pCMe->reservedBlockCount, pCMe->heapStart, pCMe->heapEnd);
}

/*
 *
 * <сводка>
 *   Функция Free
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Free(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));
    
    freeBlock((char_t *) pv, &(pCMe->listStart));
}

/*
 *
 * <сводка>
 *   Функция Realloc
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Realloc(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv, /* in */ uint32_t size) {
    /*CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));*/

    return 0;
}

/*
 *
 * <сводка>
 *   Функция Copy
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Copy(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pvDst, /* in */ voidptr_t pvSrc, /* in */ uint32_t size) {
    /*CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));*/

    return 0;
}

/*
 *
 * <сводка>
 *   Функция Fill
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Fill(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pvDst, /* in */ char_t Fill, /* in */ uint32_t size) {
    /*CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));*/

    return 0;
}

/*
 *
 * <сводка>
 *   Функция Compare
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
int16_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Compare(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv1, /* in */ voidptr_t pv2, /* in */ uint32_t size) {
    /*CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));*/

    return 0;
}