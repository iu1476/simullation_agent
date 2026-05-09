# -*- coding: utf-8 -*-
import urllib2
import urllib
import json
import os

class PlatformClient:
    def __init__(self, base_url, token=None):
        """
        初始化平台客户端
        :param base_url: 平台API基础URL
        :param token: JWT令牌
        """
        self.base_url = base_url
        self.token = token
        self.headers = {
            "Content-Type": "application/json"
        }
        if token:
            self.headers["token"] = token
    
    def login(self, username, password):
        """
        登录获取JWT令牌
        :param username: 用户名
        :param password: 密码
        :return: 登录结果
        """
        url = "{}/base/access_token".format(self.base_url)
        data = json.dumps({
            "username": username,
            "password": password
        })
        response = None
        try:
            req = urllib2.Request(url, data=data, headers=self.headers)
            response = urllib2.urlopen(req, timeout=30)
            result = json.loads(response.read())
            if result.get("code") == 200:
                self.token = result.get("data", {}).get("token") or result.get("data", {}).get("access_token")
                self.headers["token"] = self.token
            return result
        except Exception as e:
            return {"code": 500, "msg": "登录失败: {}".format(str(e))}
        finally:
            if response:
                response.close()
    
    def upload_experiment_data(self, file_path, model_id):
        """
        上传实验数据到平台
        :param file_path: 实验数据文件路径
        :param model_id: 数字模型ID
        :return: 上传结果
        """
        url = "{}/experimental_data_manager_router/create".format(self.base_url)
        data = json.dumps({
            "name": os.path.basename(file_path),
            "description": "CAE插件上传的实验数据",
            "model_id": model_id
        })
        response = None
        
        try:
            headers = {}
            headers["Content-Type"] = "application/json"
            if self.token:
                headers["token"] = self.token
            
            req = urllib2.Request(url, data=data, headers=headers)
            response = urllib2.urlopen(req, timeout=60)
            return json.loads(response.read())
        except Exception as e:
            return {"code": 500, "msg": "上传失败: {}".format(str(e))}
        finally:
            if response:
                response.close()
    
    def get_experiment_data_list(self, model_id):
        """
        获取实验数据列表
        :param model_id: 数字模型ID
        :return: 数据列表
        """
        url = "{}/experimental_data_manager_router/list".format(self.base_url)
        params = {"model_id": model_id}
        url_with_params = "{}?{}".format(url, urllib.urlencode(params))
        response = None
        
        try:
            req = urllib2.Request(url_with_params, headers=self.headers)
            response = urllib2.urlopen(req, timeout=30)
            return json.loads(response.read())
        except Exception as e:
            return {"code": 500, "msg": "查询失败: {}".format(str(e))}
        finally:
            if response:
                response.close()

    def get_experiment_data(self, data_id, split_start=None, split_end=None):
        """
        获取实验数据详情
        :param data_id: 实验数据ID
        :param split_start: 起始行
        :param split_end: 结束行
        :return: 数据详情
        """
        url = "{}/experimental_data_manager_router/get".format(self.base_url)
        params = {"data_id": data_id}
        if split_start is not None:
            params["split_start"] = split_start
        if split_end is not None:
            params["split_end"] = split_end
        url_with_params = "{}?{}".format(url, urllib.urlencode(params))
        response = None
        
        try:
            req = urllib2.Request(url_with_params, headers=self.headers)
            response = urllib2.urlopen(req, timeout=30)
            return json.loads(response.read())
        except Exception as e:
            return {"code": 500, "msg": "查询失败: {}".format(str(e))}
        finally:
            if response:
                response.close()
    
    def h5_to_csv(self, h5_file_path):
        """
        调用平台h5文件转csv文件接口
        :param h5_file_path: h5文件路径
        :return: 转换结果，包含生成的csv文件路径
        """
        url = "{}/h5tocsv_router/convert".format(self.base_url)
        # print("DEBUG: H5 to CSV URL:", url)
        # print("DEBUG: H5 file path:", h5_file_path)
        
        # 检查文件是否存在
        if not os.path.exists(h5_file_path):
            return {"code": 500, "msg": "H5文件不存在: {}".format(h5_file_path)}
        
        try:
            # 构建查询参数
            params = {"h5_file_path": h5_file_path}
            url_with_params = "{}?{}".format(url, urllib.urlencode(params))
            
            headers = {}
            if self.token:
                headers["token"] = self.token
            
            req = urllib2.Request(url_with_params, headers=headers)
            req.get_method = lambda: 'POST'
            response = urllib2.urlopen(req, timeout=60)
            result = json.loads(response.read())
            # print("DEBUG: H5 to CSV Response:", result)
            return result
            
        except urllib2.HTTPError as e:
            try:
                e.read()
            except:
                pass
            return {"code": e.code, "msg": "HTTP Error: {}".format(e.msg)}
        except Exception as e:
            return {"code": 500, "msg": "H5转CSV失败: {}".format(str(e))}
        finally:
            if 'response' in locals() and response:
                response.close()
    
    def upload_simulation_data(self, file_path):
        """
        上传仿真数据到平台
        :param file_path: 仿真数据文件路径
        :return: 上传结果
        """
        url = "{}/prediction_data_manager_router/create".format(self.base_url)
        
        # 检查文件是否存在
        if not os.path.exists(file_path):
            return {"code": 500, "msg": "文件不存在: {}".format(file_path)}
        
        try:
            # 准备FormData
            boundary = "----WebKitFormBoundary7MA4YWxkTrZu0gW"
            headers = {
                "Content-Type": "multipart/form-data; boundary={}".format(boundary),
                "token": self.token
            }
            
            # 添加data_in字段（JSON字符串）
            import time
            timestamp = int(time.time())
            # 使用更短的文件名，格式：CAE_Result_时间戳.csv
            name_with_timestamp = "CAE_Result_{}.csv".format(timestamp)
            
            data_in_dict = {
                "name": name_with_timestamp,
                "description": "CAE插件上传的仿真数据"
            }
            data_in_json = json.dumps(data_in_dict)
            
            # 读取文件内容
            with open(file_path, "rb") as f:
                file_content = f.read()
            
            # 构建multipart/form-data请求体
            body_parts = []
            
            # 添加data_in字段
            body_parts.append("--{}".format(boundary))
            body_parts.append('Content-Disposition: form-data; name="data_in"')
            body_parts.append("")
            body_parts.append(data_in_json)
            body_parts.append("")
            
            # 添加file字段
            body_parts.append("--{}".format(boundary))
            body_parts.append('Content-Disposition: form-data; name="file"; filename="{}"'.format(os.path.basename(file_path)))
            body_parts.append("Content-Type: text/csv")
            body_parts.append("")
            body_parts.append("")
            
            # 合并文本部分
            body_text = "\r\n".join(body_parts)
            
            # 构建完整的请求体
            body = body_text + file_content + "\r\n--{}--\r\n".format(boundary)
            
            req = urllib2.Request(url, data=body, headers=headers)
            response = urllib2.urlopen(req, timeout=60)
            result = json.loads(response.read())
            return result
            
        except urllib2.HTTPError as e:
            try:
                e.read()
            except:
                pass
            return {"code": e.code, "msg": "HTTP Error: {}".format(e.msg)}
        except Exception as e:
            return {"code": 500, "msg": "上传失败: {}".format(str(e))}
        finally:
            if 'response' in locals() and response:
                response.close()