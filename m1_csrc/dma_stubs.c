#include "stm32h5xx_hal.h"

/* 
 * STUBS for HAL_DMAEx_List functions to bypass compiler crash on Windows.
 * Corrected signatures to match stm32h5xx_hal_dma_ex.h
 */

HAL_StatusTypeDef HAL_DMAEx_List_Start_IT(DMA_HandleTypeDef *const hdma) {
    UNUSED(hdma);
    return HAL_ERROR;
}

HAL_StatusTypeDef HAL_DMAEx_List_BuildNode(DMA_NodeConfTypeDef const *const pNodeConfig, DMA_NodeTypeDef *const pNode) {
    UNUSED(pNodeConfig); UNUSED(pNode);
    return HAL_ERROR;
}

HAL_StatusTypeDef HAL_DMAEx_List_InsertNode(DMA_QListTypeDef *const pQList, DMA_NodeTypeDef *const pPrevNode, DMA_NodeTypeDef *const pNewNode) {
    UNUSED(pQList); UNUSED(pPrevNode); UNUSED(pNewNode);
    return HAL_ERROR;
}

HAL_StatusTypeDef HAL_DMAEx_List_SetCircularMode(DMA_QListTypeDef *const pQList) {
    UNUSED(pQList);
    return HAL_ERROR;
}

HAL_StatusTypeDef HAL_DMAEx_List_Init(DMA_HandleTypeDef *const hdma) {
    UNUSED(hdma);
    return HAL_ERROR;
}

HAL_StatusTypeDef HAL_DMAEx_List_LinkQ(DMA_HandleTypeDef *const hdma, DMA_QListTypeDef *const pQList) {
    UNUSED(hdma); UNUSED(pQList);
    return HAL_ERROR;
}
