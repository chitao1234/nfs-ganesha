/* SPDX-License-Identifier: LGPL-3.0-or-later */
/*
 *
 *
 * Copyright CEA/DAM/DIF  (2008)
 * contributeur : Philippe DENIEL   philippe.deniel@cea.fr
 *                Thomas LEIBOVICI  thomas.leibovici@cea.fr
 *
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 3 of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301 USA
 *
 * ---------------------------------------
 */

/**
 * @file    nfs_creds.h
 * @brief   Prototypes for the RPC credentials used in NFS.
 *
 * nfs_creds.h : Prototypes for the RPC credentials used in NFS.
 *
 *
 */

#ifndef _NFS_CREDS_H
#define _NFS_CREDS_H

#include <pthread.h>
#include <sys/types.h>
#include <sys/param.h>

#include "fsal_types.h"
#include "sal_data.h"

struct config_error_type;

void init_credentials(void);
void clean_credentials(void);

void export_idmap_list_cleanup(struct export_idmap_list *list);
bool export_idmap_list_append(struct export_idmap_list *list, uint32_t server,
			      uint32_t client);
bool export_idmap_list_deep_copy(struct export_idmap_list *dest,
				 const struct export_idmap_list *src);
bool export_idmap_lists_equal(const struct export_idmap_list *left,
			      const struct export_idmap_list *right);
bool export_idmap_list_validate(const char *scope, const char *kind_name,
				const struct export_idmap_list *list,
				struct config_error_type *err_type);
void export_idmap_list_assign_effective(
	struct export_idmap_list *effective,
	const struct export_idmap_list *override,
	const struct export_idmap_list *base);

void squash_setattr(struct fsal_attrlist *attr);
void apply_export_idmapping_to_creds(struct user_cred *creds);
void apply_export_idmapping_to_attrs(struct fsal_attrlist *attrs, bool to_client);
uid_t export_idmap_uid(uid_t uid, bool to_client);
gid_t export_idmap_gid(gid_t gid, bool to_client);

nfsstat4 nfs_req_creds(struct svc_req *req);

nfsstat4 nfs4_export_check_access(struct svc_req *req);

fsal_status_t nfs_access_op(struct fsal_obj_handle *hdl,
			    uint32_t requested_access, uint32_t *granted_access,
			    uint32_t *supported_access);

bool nfs_compare_clientcred(nfs_client_cred_t *cred1, nfs_client_cred_t *cred2);

int nfs_rpc_req2client_cred(struct svc_req *req, nfs_client_cred_t *pcred);

#endif /* _NFS_CREDS_H */
