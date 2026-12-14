#include "../../include/parser/PreIdentifierSet.h"
#include "clang/AST/DeclCXX.h"

void PreIdentifierSet::prepareQualifiedName()
{
        _data += _decl->getQualifiedNameAsString();
}

void PreIdentifierSet::prepareTypeSpecifics()
{
        if (auto* FD = llvm::dyn_cast<clang::FunctionDecl>(_decl))
        {
                _data += "FUNCTION " + _decl->getQualifiedNameAsString() + ' ' + std::to_string(FD->getNumParams()) + " PARAMETERS (";
                
                for (size_t i = 0; i <  FD->getNumParams(); ++i)
                {
                        _data += ' ' + FD->getParamDecl(i)->getType().getAsString();
                }

                _data += FD->isVariadic() ? ") VARIADIC" : ") NON-VARIADIC";

                if (FD->isTemplated())
                {       
                        _data += " TEMPLATED";
                        
                        unsigned int param_count {};
                        std::string param_lists_as_string {};

                        for (unsigned int i = 0; i < FD->getNumTemplateParameterLists(); ++i)
                        {
                                auto param_list { FD->getTemplateParameterList(i) };
                                param_count += param_list->size();

                                for (unsigned int j = 0; j < param_list->size(); ++j)
                                {
                                        auto param = param_list->getParam(j);
                                        param_lists_as_string += extractFullTemplateParam(param);
                                }
                        }
                
                        _data += std::to_string(param_count);
                        _data += param_lists_as_string;
                }

                else
                        _data += " NON-TEMPLATED";
        }
        
        if (auto* MD = llvm::dyn_cast<clang::CXXMethodDecl>(_decl))
        {
                if (MD->isConst() && MD->isVolatile())
                        _data += " CV [ CONST VOLATILE ]";
                else if (MD->isConst())
                        _data += " CV [ CONST ]";
                else if (MD->isVolatile())
                        _data += " CV [ VOLATILE ]";
                else
                        _data += " CV [ NONE ]";

                auto ref_qualifier = MD->getRefQualifier();

                switch(ref_qualifier)
                {
                case clang::RQ_None:
                        _data += " REF [ NONE ]";
                        break;
                case clang::RQ_LValue:
                        _data += " REF [ LValue ]";
                        break;
                case clang::RQ_RValue:
                        _data += " REF [ RValue ]";
                        break;
                }
        }

        if (auto* CD = llvm::dyn_cast<clang::CXXRecordDecl>(_decl))
        {
                switch(CD->getTagKind())
                {
                case clang::TagTypeKind::Class:
                        _data += "CLASS ";
                        break;
                case clang::TagTypeKind::Struct:
                        _data += "STRUCT ";
                        break;
                case clang::TagTypeKind::Union:
                        _data += "UNION ";
                        break;
                }

                _data += _decl->getQualifiedNameAsString();

                if (CD->isTemplated())
                {
                        _data += " TEMPLATED";

                        unsigned int param_count {};
                        std::string param_lists_as_string {};

                        for (unsigned int i = 0; i < CD->getNumTemplateParameterLists(); ++i)
                        {
                                auto param_list { CD->getTemplateParameterList(i) };
                                param_count += param_list->size();

                                for (unsigned int j = 0; j < param_list->size(); ++j)
                                {
                                        auto param = param_list->getParam(j);
                                        param_lists_as_string += extractFullTemplateParam(param);
                                }
                        }

                        _data += std::to_string(param_count);
                        _data += param_lists_as_string;
                }
        }
}

std::string PreIdentifierSet::prepareAndReturn()
{
        prepareTypeSpecifics();

        return _data;
}

std::string PreIdentifierSet::extractFullTemplateParam(clang::NamedDecl *param) const
{
        std::string result {};

        if (auto *NTTPD = llvm::dyn_cast<clang::NonTypeTemplateParmDecl>(param))
        {
                result += NTTPD->isParameterPack() ? " NON_TYPE_PACK:" : " NON_TYPE:";
                result += NTTPD->getType().getAsString();
        }

        else if (auto *TTPD = llvm::dyn_cast<clang::TemplateTypeParmDecl>(param))
        {
                result += TTPD->isParameterPack() ? " TYPE_PACK" : " TYPE";
        }

        else if (auto *TTPPD = llvm::dyn_cast<clang::TemplateTemplateParmDecl>(param))
        {
                auto paramList = TTPPD->getTemplateParameters();
                result += TTPPD->isParameterPack() ? " TEMPLATE_TEMPLATE_PACK[" : " TEMPLATE_TEMPLATE[";

                for (unsigned int i = 0; i < paramList->size(); ++i)
                {
                        result += extractFullTemplateParam(paramList->getParam(i));
                }

                result += " ]";
        }

        return result;
}