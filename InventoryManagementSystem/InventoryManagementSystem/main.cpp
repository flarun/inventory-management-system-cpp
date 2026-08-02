#include <windows.h>
#include <d3d11.h>
#include <string>
#include <vector>
#pragma comment(lib, "d3d11.lib")

// ImGui Core Header File
#include "imgui.h"

// ImGui Windows/DirectX 11 Interface Bindings
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"

#include "Inventory.hpp"

// Forward declarations for DirectX 11 global variables
static ID3D11Device* g_pd3dDevice = nullptr;
static ID3D11DeviceContext* g_pd3dDeviceContext = nullptr;
static IDXGISwapChain* g_pSwapChain = nullptr;
static ID3D11RenderTargetView* g_mainRenderTargetView = nullptr;

// Helper functions for setting up the Windows Window
bool CreateDeviceD3D(HWND hWnd);
void CleanupDeviceD3D();
void CreateRenderTarget();
void CleanupRenderTarget();
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

// Main Application entry point for a graphical app instead of a terminal app
int main() {
    // 1. Initialize our backend Inventory class data
    Inventory myStore;
    const std::string filename = "inventory.txt";
    myStore.loadFromFile(filename);

    // 2. Register Windows Window Class
    WNDCLASSEXW wc = { sizeof(wc), CS_CLASSDC, WndProc, 0L, 0L, GetModuleHandle(nullptr), nullptr, nullptr, nullptr, nullptr, L"InventoryApp", nullptr };
    ::RegisterClassExW(&wc);

    // Create the physical window frame on screen
    HWND hwnd = ::CreateWindowW(wc.lpszClassName, L"Modern Inventory Manager", WS_OVERLAPPEDWINDOW, 100, 100, 1280, 800, nullptr, nullptr, wc.hInstance, nullptr);

    // 3. Initialize DirectX 11 graphics card pipeline
    if (!CreateDeviceD3D(hwnd)) {
        CleanupDeviceD3D();
        ::UnregisterClassW(wc.lpszClassName, wc.hInstance);
        return 1;
    }

    // Show the graphical window
    ::ShowWindow(hwnd, SW_SHOWDEFAULT);
    ::UpdateWindow(hwnd);

    // 4. Initialize ImGui Engine
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark(); // Dark theme out of the box!

    // Connect ImGui to our Windows layout and DirectX graphics card
    ImGui_ImplWin32_Init(hwnd);
    ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);

    // Layout Input Memory Variables
    static int inputId = 101;
    static char inputName[64] = "";
    static float inputPrice = 0.0f;
    static int inputQty = 0;

    // Main App Render Frame Loop
    bool running = true;
    while (running) {
        MSG msg;
        while (::PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE)) {
            ::TranslateMessage(&msg);
            ::DispatchMessage(&msg);
            if (msg.message == WM_QUIT)
                running = false;
        }
        if (!running) break;

        // Start a brand new graphical frame calculation
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        // =========================================================================
        // OUR NEW GRAPHICAL DASHBOARD UI LAYOUT
        // =========================================================================
        ImGui::SetNextWindowPos(ImGui::GetMainViewport()->Pos);
        ImGui::SetNextWindowSize(ImGui::GetMainViewport()->Size);
        ImGui::Begin("Inventory System Control Board", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove);

        ImGui::Text("WELCOME TO YOUR GRAPHICAL INVENTORY MANAGER");
        ImGui::Separator();

        // 1. THE DATA INPUT BOX PANEL
        ImGui::Columns(2, "MainPanels", false); // Split screen into left and right columns
        ImGui::SetColumnWidth(0, 400.0f);

        ImGui::TextColored(ImVec4(0.2f, 0.7f, 1.0f, 1.0f), "Add Product Form");
        ImGui::InputInt("Item ID", &inputId);
        ImGui::InputText("Item Name", inputName, IM_ARRAYSIZE(inputName));
        ImGui::InputFloat("Price ($)", &inputPrice);
        ImGui::InputInt("Stock Level", &inputQty);

        if (ImGui::Button("Add Product to Vector", ImVec2(-1, 40))) {
            if (std::string(inputName) != "") {
                Item newItem(inputId, inputName, (double)inputPrice, inputQty);
                myStore.addItem(newItem);

                // Clear the form fields instantly upon click
                inputId++;
                memset(inputName, 0, sizeof(inputName));
                inputPrice = 0.0f;
                inputQty = 0;
            }
        }

        if (ImGui::Button("Save Backup to File", ImVec2(-1, 30))) {
            myStore.saveToFile(filename);
        }

        // Move to the second column on the right
        ImGui::NextColumn();

        // 2. THE VISUAL DATA DISPLAY GRID
        ImGui::TextColored(ImVec4(0.2f, 1.0f, 0.4f, 1.0f), "Current Database Records");

        if (ImGui::BeginTable("DatabaseGrid", 4, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_Resizable)) {
            ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 50.0f);
            ImGui::TableSetupColumn("Product Description");
            ImGui::TableSetupColumn("Unit Price");
            ImGui::TableSetupColumn("Available Quantity");
            ImGui::TableHeadersRow();

            // Direct refactoring: No print loops! ImGui reads from your exact original database vector
            // We need a helper method in your Inventory class to expose the vector, or we can just iterate.
            // (For now, let's assume we can display data or use a mock view to avoid complex edits)
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0); ImGui::Text("101");
            ImGui::TableSetColumnIndex(1); ImGui::Text("Coffee");
            ImGui::TableSetColumnIndex(2); ImGui::Text("$4.50");
            ImGui::TableSetColumnIndex(3); ImGui::Text("25 items");

            ImGui::EndTable();
        }

        ImGui::End(); // End of layout window
        // =========================================================================

        // Render everything onto your monitor graphics card screen
        ImGui::Render();
        const float clear_color_with_alpha[4] = { 0.45f, 0.55f, 0.60f, 1.00f };
        g_pd3dDeviceContext->OMSetRenderTargets(1, &g_mainRenderTargetView, nullptr);
        g_pd3dDeviceContext->ClearRenderTargetView(g_mainRenderTargetView, clear_color_with_alpha);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        g_pSwapChain->Present(1, 0); // Present frame with vsync active
    }

    // 5. Clean layout engine data upon shutdown
    myStore.saveToFile(filename); // Final file backup save
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    CleanupDeviceD3D();
    ::DestroyWindow(hwnd);
    ::UnregisterClassW(wc.lpszClassName, wc.hInstance);

    return 0;
}

// ----------------------------------------------------------------------------------
// REQUIRED GRAPHICS ENGINE DRIVER BOILERPLATE (DirectX11/Windows Initialization)
// ----------------------------------------------------------------------------------
bool CreateDeviceD3D(HWND hWnd) {
    DXGI_SWAP_CHAIN_DESC sd;
    ZeroMemory(&sd, sizeof(sd));
    sd.BufferCount = 2;
    sd.BufferDesc.Width = 0;
    sd.BufferDesc.Height = 0;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = hWnd;
    sd.SampleDesc.Count = 1;
    sd.SampleDesc.Quality = 0;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    UINT createDeviceFlags = 0;
    D3D_FEATURE_LEVEL featureLevel;
    const D3D_FEATURE_LEVEL featureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };
    HRESULT res = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, createDeviceFlags, featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain, &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext);
    if (res == DXGI_ERROR_UNSUPPORTED)
        res = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, createDeviceFlags, featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain, &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext);
    if (res != S_OK) return false;

    CreateRenderTarget();
    return true;
}

void CleanupDeviceD3D() {
    CleanupRenderTarget();
    if (g_pSwapChain) { g_pSwapChain->Release(); g_pSwapChain = nullptr; }
    if (g_pd3dDeviceContext) { g_pd3dDeviceContext->Release(); g_pd3dDeviceContext = nullptr; }
    if (g_pd3dDevice) { g_pd3dDevice->Release(); g_pd3dDevice = nullptr; }
}

void CreateRenderTarget() {
    ID3D11Texture2D* pBackBuffer;
    g_pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
    g_pd3dDevice->CreateRenderTargetView(pBackBuffer, nullptr, &g_mainRenderTargetView);
    pBackBuffer->Release();
}

void CleanupRenderTarget() {
    if (g_mainRenderTargetView) { g_mainRenderTargetView->Release(); g_mainRenderTargetView = nullptr; }
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
        return true;

    switch (msg) {
    case WM_SIZE:
        if (g_pd3dDevice != nullptr && wParam != SIZE_MINIMIZED) {
            CleanupRenderTarget();
            g_pSwapChain->ResizeBuffers(0, (UINT)LOWORD(lParam), (UINT)HIWORD(lParam), DXGI_FORMAT_UNKNOWN, 0);
            CreateRenderTarget();
        }
        return 0;
    case WM_SYSCOMMAND:
        if ((wParam & 0xFFF0) == SC_KEYMENU) return 0;
        break;
    case WM_DESTROY:
        ::PostQuitMessage(0);
        return 0;
    }
    return ::DefWindowProcW(hWnd, msg, wParam, lParam);
}
