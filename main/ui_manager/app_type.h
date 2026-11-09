#ifndef APP_TYPE_DECLARATION
#define APP_TYPE_DECLARATION

typedef struct
{
    char  *name;
    void  (*function_start) (void);
    void  (*function_return) (void);

} app_description_t;

#endif


/*
        Template declaration function :

#ifdef __cplusplus
    // c++ code here
    namespace f_app_ui 
    {
        void get_app_declaration(app_description_t* MyApp, void (*callback_func) (void));
    }
#endif

        Template définition :

namespace f_app_ui
{
    void get_app_declaration(app_description_t* MyApp, void (*callback_func)(void))
    {

        MyApp->name             = "FirstApp";       // your name app
        MyApp->function_start   = &start_first_app; // you function to run app
        MyApp->function_return  = callback_func;
    }
}

   /!\ got to ui_manager.cpp  to add your application in the list :

void init_local_manager()
{ 
        // add here
    f_app_ui::get_app_declaration(&list_app[0], &start_ui_lyri_app);
}

*/